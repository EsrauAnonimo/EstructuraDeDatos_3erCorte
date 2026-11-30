"""
Module: road_geometry.py
Description: Trazado real por carretera de cada tramo del grafo (solo para dibujar).

    El grafo sigue siendo el mismo (ciudades = nodos, conexiones = aristas con
    distancia, tiempo, peajes y combustible). Este módulo solo obtiene la forma
    de la carretera entre dos ciudades para que el mapa la dibuje sobre las vías
    reales en lugar de una línea recta.

    - Fuente: OSRM (router.project-osrm.org), servicio libre basado en OpenStreetMap.
    - Caché en disco (road_geometry.json) para no consultar internet cada vez.
    - Si no hay internet, se usa una línea recta entre las dos ciudades.

Uso por consola (precalcula todos los tramos de graph_data.json):
    python road_geometry.py
"""

import json
import os
import threading
import urllib.request

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
CACHE_PATH = os.path.join(BASE_DIR, "road_geometry.json")
OSRM_URL = ("https://router.project-osrm.org/route/v1/driving/"
            "{lon1},{lat1};{lon2},{lat2}?overview=simplified&geometries=geojson")
USER_AGENT = "PERA-Parcial3/1.0 (proyecto academico)"

_lock = threading.Lock()
_cache: dict | None = None


def pair_key(a: str, b: str) -> str:
    """Clave del tramo sin importar el sentido: 'BOG|MDE' == 'MDE|BOG'."""
    return "|".join(sorted((a, b)))


def _endpoints_key(city_a: dict, city_b: dict) -> list:
    """Coordenadas de los extremos (ordenados por id) para detectar si una ciudad se movió."""
    ordered = sorted((city_a, city_b), key=lambda c: c["id"])
    return [[round(c["lat"], 4), round(c["lon"], 4)] for c in ordered]


def _load_cache() -> dict:
    global _cache
    if _cache is None:
        try:
            with open(CACHE_PATH, encoding="utf-8") as fh:
                _cache = json.load(fh)
        except (OSError, ValueError):
            _cache = {}
    return _cache


def _save_cache():
    tmp = CACHE_PATH + ".tmp"
    with open(tmp, "w", encoding="utf-8") as fh:
        json.dump(_cache, fh, ensure_ascii=False, separators=(",", ":"))
    os.replace(tmp, CACHE_PATH)


def cached_geometry(city_a: dict, city_b: dict) -> list | None:
    """
    Trazado [[lat, lon], ...] orientado de city_a a city_b, o None si no está
    en caché (o si alguna de las ciudades cambió de coordenadas).
    """
    with _lock:
        entry = _load_cache().get(pair_key(city_a["id"], city_b["id"]))
    if not entry or entry.get("ends") != _endpoints_key(city_a, city_b):
        return None
    coords = entry["coords"]
    # La caché guarda el trazado del id menor al mayor
    return coords if city_a["id"] < city_b["id"] else coords[::-1]


def geometry(city_a: dict, city_b: dict) -> list:
    """Trazado en caché o, si no existe, línea recta entre las dos ciudades."""
    return cached_geometry(city_a, city_b) or [[city_a["lat"], city_a["lon"]], [city_b["lat"], city_b["lon"]]]


def fetch_geometry(city_a: dict, city_b: dict, timeout: float = 15.0) -> bool:
    """Consulta OSRM y guarda el trazado en caché. Retorna True si tuvo éxito."""
    first, second = sorted((city_a, city_b), key=lambda c: c["id"])
    url = OSRM_URL.format(lon1=first["lon"], lat1=first["lat"], lon2=second["lon"], lat2=second["lat"])
    request = urllib.request.Request(url, headers={"User-Agent": USER_AGENT})
    try:
        with urllib.request.urlopen(request, timeout=timeout) as resp:
            data = json.loads(resp.read().decode("utf-8"))
        line = data["routes"][0]["geometry"]["coordinates"]  # [[lon, lat], ...]
    except Exception:  # sin internet, servicio caído o respuesta inesperada
        return False

    coords = [[round(lat, 5), round(lon, 5)] for lon, lat in line]
    coords[0] = [first["lat"], first["lon"]]
    coords[-1] = [second["lat"], second["lon"]]
    with _lock:
        _load_cache()[pair_key(first["id"], second["id"])] = {
            "ends": _endpoints_key(first, second),
            "coords": coords,
        }
        _save_cache()
    return True


def missing_pairs(cities: dict, edges: list[dict]) -> list[tuple[dict, dict]]:
    """Tramos del grafo cuyo trazado aún no está en caché."""
    seen, missing = set(), []
    for edge in edges:
        a, b = cities.get(edge["from"]), cities.get(edge["to"])
        key = pair_key(edge["from"], edge["to"])
        if a and b and key not in seen:
            seen.add(key)
            if cached_geometry(a, b) is None:
                missing.append((a, b))
    return missing


if __name__ == "__main__":
    import time

    with open(os.path.join(BASE_DIR, "graph_data.json"), encoding="utf-8") as fh:
        data = json.load(fh)
    city_map = {c["id"]: c for c in data["cities"]}
    pending = missing_pairs(city_map, data["edges"])
    print(f"Tramos sin trazado: {len(pending)}")
    for a, b in pending:
        ok = fetch_geometry(a, b)
        print(f"  {a['id']} - {b['id']}: {'ok' if ok else 'ERROR'}")
        time.sleep(1.1)  # política de uso del servidor público de OSRM: 1 consulta/segundo
