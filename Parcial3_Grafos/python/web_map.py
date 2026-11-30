"""
Module: web_map.py
Description: Mapa real e interactivo de la red vial (Leaflet dentro de QWebEngineView).

    - Mosaicos tipo Google Maps (CARTO Voyager) más vistas Satélite, Relieve y Oscuro.
    - Cada arista del grafo se dibuja sobre la carretera real (road_geometry.py).
    - La ruta de Dijkstra se resalta en azul con animación, origen (A) y destino (B).
    - Misma interfaz que graph_view.GraphCanvas: señal city_clicked y update_view().

    No requiere clave de API. Si no hay internet, emite 'unavailable' para que la
    interfaz vuelva a la vista de grafo de matplotlib.
"""

import json
import os
import threading
import time

# Igual que en Parcial_3_XX.py: evita que Chromium deje el mapa en blanco en Windows.
os.environ.setdefault("QTWEBENGINE_CHROMIUM_FLAGS", "--disable-gpu --no-sandbox --disable-software-rasterizer")

from PyQt6.QtCore import QFile, QIODevice, QObject, Qt, QTimer, QUrl, pyqtSignal, pyqtSlot
from PyQt6.QtWebChannel import QWebChannel
from PyQt6.QtWebEngineCore import QWebEnginePage, QWebEngineSettings
from PyQt6.QtWebEngineWidgets import QWebEngineView

import road_geometry
from graph import Graph
from graph_view import graph_signature

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
TEMPLATE_PATH = os.path.join(BASE_DIR, "road_map.html")
READY_TIMEOUT_MS = 15000


def _qwebchannel_js() -> str:
    """Contenido de qwebchannel.js (incluido en Qt) para insertarlo en la página."""
    fh = QFile(":/qtwebchannel/qwebchannel.js")
    if fh.open(QIODevice.OpenModeFlag.ReadOnly):
        try:
            return bytes(fh.readAll()).decode("utf-8")
        finally:
            fh.close()
    return ""


class _Page(QWebEnginePage):
    """Página que muestra en consola los errores de JavaScript del mapa (útil para depurar)."""

    def javaScriptConsoleMessage(self, level, message, line, source):
        if level == QWebEnginePage.JavaScriptConsoleMessageLevel.ErrorMessageLevel:
            print(f"[PERA] Error JS en el mapa (línea {line}): {message}")


class _Bridge(QObject):
    """Objeto expuesto a JavaScript: recibe clics y el aviso de página lista."""

    clicked = pyqtSignal(str, int)
    ready = pyqtSignal(bool)

    @pyqtSlot(str, int)
    def cityClicked(self, city_id: str, button: int):
        self.clicked.emit(city_id, button)

    @pyqtSlot(bool)
    def pageReady(self, ok: bool):
        self.ready.emit(ok)


class RoadMapView(QWebEngineView):
    """Mapa geográfico real con el grafo dibujado sobre las carreteras."""

    # (id_ciudad, botón): 1 = clic izquierdo (origen), 3 = clic derecho (destino)
    city_clicked = pyqtSignal(str, int)
    # El mapa no pudo cargarse (sin internet o sin WebEngine funcional)
    unavailable = pyqtSignal()
    available_again = pyqtSignal()
    _geometry_fetched = pyqtSignal()

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setContextMenuPolicy(Qt.ContextMenuPolicy.NoContextMenu)
        self.setPage(_Page(self))
        self.setMinimumSize(300, 300)

        settings = self.page().settings()
        settings.setAttribute(QWebEngineSettings.WebAttribute.LocalContentCanAccessRemoteUrls, True)

        self._bridge = _Bridge(self)
        self._bridge.clicked.connect(self.city_clicked)
        self._bridge.ready.connect(self._on_page_ready)
        self._channel = QWebChannel(self.page())
        self._channel.registerObject("bridge", self._bridge)
        self.page().setWebChannel(self._channel)

        self._ready = False
        self._failed = False
        self._last_args = None
        self._net_key = None
        self._route_key = None
        self._fetching = False
        self._attempted = set()   # tramos ya consultados en esta sesión (no se reintentan)
        self._fitted_path = ()
        self._geometry_fetched.connect(self._on_geometry_fetched)

        with open(TEMPLATE_PATH, encoding="utf-8") as fh:
            html = fh.read()
        js = _qwebchannel_js()
        if js:
            html = html.replace("/*QWEBCHANNEL_JS*/", js)
        else:
            html = html.replace("<script>/*QWEBCHANNEL_JS*/</script>",
                                '<script src="qrc:///qtwebchannel/qwebchannel.js"></script>')
        self.setHtml(html, QUrl.fromLocalFile(BASE_DIR + os.sep))

        self.loadFinished.connect(self._on_load_finished)
        QTimer.singleShot(READY_TIMEOUT_MS, self._check_ready_timeout)

    # ------------------------------------------------------------------ carga de la página
    @property
    def is_available(self) -> bool:
        return not self._failed

    def _on_load_finished(self, ok: bool):
        if not ok:
            self._fail()

    def _check_ready_timeout(self):
        if not self._ready:
            self._fail()

    def _fail(self):
        if not self._failed and not self._ready:
            self._failed = True
            print("[PERA] Mapa real no disponible; se usa la vista de grafo.")
            self.unavailable.emit()

    def _on_page_ready(self, ok: bool):
        if not ok:
            self._fail()
            return
        self._ready = True
        if self._failed:  # llegó tarde (carga lenta): el mapa vuelve a estar disponible
            self._failed = False
            self.available_again.emit()
        # Enviar el último estado conocido (llegó antes de que la página estuviera lista)
        self._net_key = self._route_key = None
        if self._last_args:
            self.update_view(*self._last_args)

    def _js(self, script: str):
        if self._ready:
            self.page().runJavaScript(script)

    # ------------------------------------------------------------------ datos -> JavaScript
    @staticmethod
    def _network_payload(graph: Graph) -> dict:
        cities = {c["id"]: c for c in graph.get_cities()}
        pairs = {}
        for edge in graph.get_edges():
            a, b = edge["from"], edge["to"]
            if a not in cities or b not in cities:
                continue
            key = road_geometry.pair_key(a, b)
            usable = edge.get("active", True) and cities[a].get("active", True) and cities[b].get("active", True)
            if key in pairs:
                pairs[key]["active"] = pairs[key]["active"] or usable
                continue
            pairs[key] = {
                "a": a, "b": b,
                "aName": cities[a]["name"], "bName": cities[b]["name"],
                "km": edge.get("distance_km", 0), "hours": edge.get("time_hours", 0),
                "toll": edge.get("toll_cost_cop", 0), "fuel": edge.get("fuel_cost_cop", 0),
                "active": usable,
                "coords": road_geometry.geometry(cities[a], cities[b]),
            }
        return {
            "cities": [
                {"id": cid, "name": c["name"], "department": c.get("department", ""),
                 "lat": c["lat"], "lon": c["lon"], "active": c.get("active", True),
                 "fuel": c.get("fuel_price_cop", 0)}
                for cid, c in cities.items()
            ],
            "edges": list(pairs.values()),
        }

    @staticmethod
    def _route_payload(graph: Graph, path, origin, destination) -> dict | None:
        if not origin and not destination and not path:
            return None
        cities = {c["id"]: c for c in graph.get_cities()}
        legs = []
        for u, v in zip(path or [], (path or [])[1:]):
            if u in cities and v in cities:
                edge = graph.adj.get(u, {}).get(v, {})
                legs.append({
                    "from": u, "to": v,
                    "fromName": cities[u]["name"], "toName": cities[v]["name"],
                    "km": edge.get("distance_km", 0), "hours": edge.get("time_hours", 0),
                    "coords": road_geometry.geometry(cities[u], cities[v]),
                })
        return {"path": list(path or []), "origin": origin, "destination": destination, "legs": legs}

    # ------------------------------------------------------------------ API pública (como GraphCanvas)
    def update_view(self, graph: Graph, path=None, origin=None, destination=None) -> bool:
        """Envía al mapa solo lo que cambió (red y/o ruta). Retorna True si hubo cambios."""
        self._last_args = (graph, path, origin, destination)
        self._start_geometry_fetch(graph)
        if not self._ready:
            return False

        net_key = graph_signature(graph)
        route_key = (tuple(path or []), origin, destination)
        changed = False
        if net_key != self._net_key:
            self._js(f"PERA.setNetwork({json.dumps(self._network_payload(graph))});")
            self._net_key = net_key
            self._route_key = None
            changed = True
        if route_key != self._route_key:
            # Solo se reencuadra el mapa cuando hay una ruta nueva que mostrar
            fit = bool(path) and route_key[0] != self._fitted_path
            self._fitted_path = route_key[0]
            payload = self._route_payload(graph, path, origin, destination)
            self._js(f"PERA.setRoute({json.dumps(payload)}, {json.dumps(fit)});")
            self._route_key = route_key
            changed = True
        return changed

    def reset_view(self):
        self._js("PERA.fit();")

    # ------------------------------------------------------------------ trazados de carretera
    def _start_geometry_fetch(self, graph: Graph):
        """Descarga en segundo plano los trazados que falten (p. ej. ciudades nuevas)."""
        if self._fetching:
            return
        cities = {c["id"]: c for c in graph.get_cities()}
        missing = [(a, b) for a, b in road_geometry.missing_pairs(cities, graph.get_edges())
                   if road_geometry.pair_key(a["id"], b["id"]) not in self._attempted]
        if not missing:
            return
        self._attempted.update(road_geometry.pair_key(a["id"], b["id"]) for a, b in missing)
        self._fetching = True

        def worker():
            fetched = 0
            for a, b in missing:
                if road_geometry.fetch_geometry(dict(a), dict(b)):
                    fetched += 1
                time.sleep(1.1)  # 1 consulta/segundo (política del servidor público OSRM)
            self._fetching = False
            if fetched:
                self._geometry_fetched.emit()

        threading.Thread(target=worker, daemon=True).start()

    def _on_geometry_fetched(self):
        self._net_key = self._route_key = None
        if self._last_args:
            self.update_view(*self._last_args)
