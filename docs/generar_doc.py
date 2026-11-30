"""
Module: generar_doc.py
Description: Generates the technical specification Word document (.docx) for
             Taller 3 (AVL Trees - PAA) and Parcial 3 (Directed Graphs - PERA),
             including high-resolution UML diagrams rendered via Graphviz and Matplotlib.
"""

import os
import tempfile
import graphviz
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.patches as patches

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor


# Colores institucionales del documento
COLOR_PRIMARY = RGBColor(0x1E, 0x3A, 0x8A)
COLOR_ACCENT = RGBColor(0x25, 0x63, 0xEB)
COLOR_TEXT = RGBColor(0x1E, 0x29, 0x3B)
COLOR_MUTED = RGBColor(0x64, 0x74, 0x8B)


def _set_cell_bg(cell, hex_color: str):
    """Aplica color de fondo a una celda de tabla en python-docx."""
    shading = OxmlElement("w:shd")
    shading.set(qn("w:fill"), hex_color)
    cell._tc.get_or_add_tcPr().append(shading)


def _add_styled_table(doc: Document, headers: list[str], rows: list[list[str]]):
    """Agrega una tabla con encabezado azul y filas alternadas."""
    table = doc.add_table(rows=1 + len(rows), cols=len(headers))
    table.style = "Table Grid"
    table.alignment = WD_TABLE_ALIGNMENT.CENTER

    hdr_cells = table.rows[0].cells
    for idx, text in enumerate(headers):
        hdr_cells[idx].text = text
        _set_cell_bg(hdr_cells[idx], "1E3A8A")
        for p in hdr_cells[idx].paragraphs:
            for run in p.runs:
                run.bold = True
                run.font.size = Pt(9.5)
                run.font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)

    for r_idx, row_data in enumerate(rows):
        row_cells = table.rows[r_idx + 1].cells
        bg = "F8FAFC" if r_idx % 2 == 1 else "FFFFFF"
        for c_idx, val in enumerate(row_data):
            row_cells[c_idx].text = val
            _set_cell_bg(row_cells[c_idx], bg)
            for p in row_cells[c_idx].paragraphs:
                for run in p.runs:
                    run.font.size = Pt(9.5)
                    run.font.color.rgb = COLOR_TEXT

    doc.add_paragraph()


def _add_heading(doc: Document, text: str, level: int = 1):
    """Agrega un encabezado con tipografía y color consistente."""
    h = doc.add_heading(text, level=level)
    for run in h.runs:
        run.font.name = "Calibri"
        run.font.color.rgb = COLOR_PRIMARY if level == 1 else COLOR_ACCENT
    return h


# ==============================================================================
# GENERADORES DE DIAGRAMAS UML EN PNG
# ==============================================================================

def _render_use_case_diagram(out_dir: str) -> str:
    """Genera el Diagrama de Casos de Uso usando Graphviz."""
    dot = graphviz.Digraph("CasosUso", format="png")
    dot.attr(rankdir="LR", dpi="220", bgcolor="white", fontname="Segoe UI", nodesep="0.35", ranksep="0.8")
    dot.attr("node", fontname="Segoe UI", fontsize="10")
    dot.attr("edge", fontname="Segoe UI", fontsize="9", color="#475569")

    dot.node("Usuario", "Usuario\n(Estudiante / Analista)", shape="box", style="filled,rounded",
             fillcolor="#DBEAFE", color="#1D4ED8", penwidth="2")
    dot.node("Sistema", "Sistema de\nPersistencia JSON", shape="box", style="filled,rounded",
             fillcolor="#E2E8F0", color="#475569", penwidth="1.5")

    with dot.subgraph(name="cluster_system") as c:
        c.attr(label="Módulos del Sistema — 3er Corte (PAA y PERA)", style="rounded,filled",
               fillcolor="#F8FAFC", color="#94A3B8", fontsize="11", fontcolor="#0F172A")

        with c.subgraph(name="cluster_avl") as c_avl:
            c_avl.attr(label="Taller 3: Árboles AVL (PAA)", style="dashed,rounded", color="#2563EB", fontcolor="#1E40AF")
            c_avl.node("UC1", "Insertar y Balancear\nNodo (LL/RR/LR/RL)", shape="ellipse", style="filled", fillcolor="#EFF6FF", color="#2563EB")
            c_avl.node("UC2", "Buscar, Modificar\ny Eliminar Nodo", shape="ellipse", style="filled", fillcolor="#EFF6FF", color="#2563EB")
            c_avl.node("UC3", "Activar / Desactivar\nNodo (Borrado Lógico)", shape="ellipse", style="filled", fillcolor="#EFF6FF", color="#2563EB")
            c_avl.node("UC4", "Visualizar Recorridos\ny Animación 60 FPS", shape="ellipse", style="filled", fillcolor="#EFF6FF", color="#2563EB")

        with c.subgraph(name="cluster_pera") as c_pera:
            c_pera.attr(label="Parcial 3: Grafos PERA", style="dashed,rounded", color="#16A34A", fontcolor="#166534")
            c_pera.node("UC5", "Calcular Ruta Óptima\n(Dijkstra Simple / Comb.)", shape="ellipse", style="filled", fillcolor="#F0FDF4", color="#16A34A")
            c_pera.node("UC6", "Gestionar Ciudades\ny Aristas (CRUD)", shape="ellipse", style="filled", fillcolor="#F0FDF4", color="#16A34A")
            c_pera.node("UC7", "Activar / Desactivar\nNodos y Rutas", shape="ellipse", style="filled", fillcolor="#F0FDF4", color="#16A34A")
            c_pera.node("UC8", "Consultar Dashboard\ny Mapa Folium / OSRM", shape="ellipse", style="filled", fillcolor="#F0FDF4", color="#16A34A")

        c.node("UC9", "Cargar / Guardar\nDatos JSON (.bak)", shape="ellipse", style="filled", fillcolor="#FEF3C7", color="#D97706")

    for uc in ["UC1", "UC2", "UC3", "UC4", "UC5", "UC6", "UC7", "UC8"]:
        dot.edge("Usuario", uc)

    for uc in ["UC1", "UC2", "UC3", "UC6", "UC7"]:
        dot.edge(uc, "UC9", style="dashed", label="«include»")

    dot.edge("UC9", "Sistema")

    out_path = os.path.join(out_dir, "uml_casos_uso")
    return dot.render(filename=out_path, cleanup=True)


def _render_sequence_diagram(
    out_path: str,
    title: str,
    participants: list[str],
    messages: list[tuple[int, int, str, bool]],
    note_box: tuple[int, int, float, float, str] = None,
) -> str:
    """Dibuja un Diagrama de Secuencia UML limpio en Matplotlib y lo guarda como PNG."""
    n_cols = len(participants)
    n_msgs = len(messages)
    fig_w = max(8.5, n_cols * 2.3)
    fig_h = max(4.8, 1.8 + n_msgs * 0.58)

    fig, ax = plt.subplots(figsize=(fig_w, fig_h), dpi=220)
    ax.set_xlim(-0.6, n_cols - 0.4)
    ax.set_ylim(-0.4, n_msgs + 2.0)
    ax.axis("off")

    ax.text((n_cols - 1) / 2, n_msgs + 1.65, title, ha="center", va="center",
            fontsize=11.5, fontweight="bold", color="#0F172A")

    # Cajas de participantes y líneas de vida
    for idx, label in enumerate(participants):
        box = patches.FancyBboxPatch(
            (idx - 0.42, n_msgs + 0.60), 0.84, 0.58,
            boxstyle="round,pad=0.05", facecolor="#DBEAFE", edgecolor="#1D4ED8", linewidth=1.4, zorder=3
        )
        ax.add_patch(box)
        ax.text(idx, n_msgs + 0.89, label, ha="center", va="center",
                fontsize=8.8, fontweight="bold", color="#1E293B", zorder=4)
        ax.plot([idx, idx], [0.0, n_msgs + 0.60], linestyle="--", color="#94A3B8", linewidth=1.1, zorder=1)

    # Caja opcional alt/opt
    if note_box:
        x0, x1, y_top, y_bot, box_lbl = note_box
        rect = patches.Rectangle(
            (x0 - 0.35, y_bot), (x1 - x0) + 0.7, y_top - y_bot,
            linewidth=1.1, edgecolor="#2563EB", facecolor="#EFF6FF", alpha=0.35, zorder=0
        )
        ax.add_patch(rect)
        ax.text(x0 - 0.31, y_top - 0.10, box_lbl, fontsize=7.5, fontweight="bold",
                color="#1D4ED8", ha="left", va="top",
                bbox=dict(boxstyle="square,pad=0.12", fc="#EFF6FF", ec="none", alpha=0.95), zorder=2)

    # Mensajes
    for step_idx, (src, dst, text, is_return) in enumerate(messages):
        y = n_msgs - step_idx - 0.05
        style = "--" if is_return else "-"
        color = "#475569" if is_return else "#0F172A"
        if src == dst:
            # Auto-llamada
            ax.plot([src, src + 0.25, src + 0.25, src], [y, y, y - 0.22, y - 0.22],
                    color=color, linewidth=1.2, zorder=3)
            ax.annotate("", xy=(src + 0.02, y - 0.22), xytext=(src + 0.1, y - 0.22),
                        arrowprops=dict(arrowstyle="->", color=color, lw=1.2), zorder=3)
            ax.text(src + 0.29, y - 0.10, text, ha="left", va="center", fontsize=8.0, color=color,
                    bbox=dict(boxstyle="square,pad=0.1", fc="white", ec="none", alpha=0.9), zorder=4)
        else:
            offset = 0.04 if dst > src else -0.04
            ax.annotate(
                "", xy=(dst - offset, y), xytext=(src + offset, y),
                arrowprops=dict(arrowstyle="->", linestyle=style, color=color, lw=1.3), zorder=3
            )
            mid_x = (src + dst) / 2
            ax.text(mid_x, y + 0.12, text, ha="center", va="bottom", fontsize=8.0,
                    color=color, bbox=dict(boxstyle="square,pad=0.1", fc="white", ec="none", alpha=0.9), zorder=4)

    plt.tight_layout()
    fig.savefig(out_path, dpi=220, bbox_inches="tight", facecolor="white")
    plt.close(fig)
    return out_path


def _render_state_avl_diagram(out_dir: str) -> str:
    """Genera el Diagrama de Estados de un Nodo AVL usando Graphviz."""
    dot = graphviz.Digraph("EstadoAVL", format="png")
    dot.attr(rankdir="LR", dpi="220", bgcolor="white", fontname="Segoe UI", nodesep="0.55", ranksep="0.9")
    dot.attr("node", fontname="Segoe UI", fontsize="10")
    dot.attr("edge", fontname="Segoe UI", fontsize="9", color="#334155")

    dot.node("Start", "", shape="circle", width="0.25", style="filled", fillcolor="#0F172A")
    dot.node("End", "", shape="doublecircle", width="0.25", style="filled", fillcolor="#0F172A")
    dot.node("Activo", "Nodo Activo\n(active = True)", shape="box", style="filled,rounded",
             fillcolor="#BBF7D0", color="#16A34A", penwidth="2")
    dot.node("Inactivo", "Nodo Inactivo\n(active = False / Borrado Lógico)", shape="box", style="filled,rounded,dashed",
             fillcolor="#E5E7EB", color="#64748B", penwidth="1.8")

    dot.edge("Start", "Activo", label="insert(clave)")
    dot.edge("Activo", "Activo", label="rebalance() [LL/RR/LR/RL]\no modify(valor)")
    dot.edge("Activo", "Inactivo", label="deactivate(clave)")
    dot.edge("Inactivo", "Activo", label="activate(clave)")
    dot.edge("Activo", "End", label="delete(clave) física")
    dot.edge("Inactivo", "End", label="delete(clave) física")

    return dot.render(filename=os.path.join(out_dir, "uml_estado_avl"), cleanup=True)


def _render_state_graph_diagram(out_dir: str) -> str:
    """Genera el Diagrama de Estados de una Ciudad/Ruta en PERA usando Graphviz."""
    dot = graphviz.Digraph("EstadoPERA", format="png")
    dot.attr(rankdir="LR", dpi="220", bgcolor="white", fontname="Segoe UI", nodesep="0.5", ranksep="0.85")
    dot.attr("node", fontname="Segoe UI", fontsize="10")
    dot.attr("edge", fontname="Segoe UI", fontsize="9", color="#334155")

    dot.node("Start", "", shape="circle", width="0.25", style="filled", fillcolor="#0F172A")
    dot.node("End", "", shape="doublecircle", width="0.25", style="filled", fillcolor="#0F172A")
    dot.node("Activa", "Ciudad / Ruta Activa\n(active = True)", shape="box", style="filled,rounded",
             fillcolor="#DBEAFE", color="#2563EB", penwidth="2")
    dot.node("Evaluada", "Evaluada en Dijkstra\n(Elegible en Ruta)", shape="box", style="filled,rounded",
             fillcolor="#FEF3C7", color="#D97706", penwidth="1.8")
    dot.node("Desactivada", "Desactivada\n(active = False)", shape="box", style="filled,rounded,dashed",
             fillcolor="#E5E7EB", color="#64748B", penwidth="1.8")

    dot.edge("Start", "Activa", label="load_from_json() / add")
    dot.edge("Activa", "Evaluada", label="shortest_path()")
    dot.edge("Evaluada", "Activa", label="fin de consulta")
    dot.edge("Activa", "Desactivada", label="deactivate_city() /\nset_edge_active(False)")
    dot.edge("Desactivada", "Activa", label="activate_city() /\nset_edge_active(True)")
    dot.edge("Desactivada", "Desactivada", label="ignorada por Dijkstra")
    dot.edge("Activa", "End", label="remove_city() / remove_edge()")
    dot.edge("Desactivada", "End", label="remove_city() / remove_edge()")

    return dot.render(filename=os.path.join(out_dir, "uml_estado_pera"), cleanup=True)


# ==============================================================================
# GENERACIÓN DEL DOCUMENTO WORD
# ==============================================================================

def build_document(output_docx: str):
    """Construye el archivo Word completo con estilos, tablas y diagramas UML."""
    doc = Document()

    # Configurar márgenes estándar
    for section in doc.sections:
        section.top_margin = Inches(0.9)
        section.bottom_margin = Inches(0.9)
        section.left_margin = Inches(0.95)
        section.right_margin = Inches(0.95)

    # Estilo base Normal
    normal_style = doc.styles["Normal"]
    normal_style.font.name = "Calibri"
    normal_style.font.size = Pt(11)
    normal_style.font.color.rgb = COLOR_TEXT

    with tempfile.TemporaryDirectory() as tmp_dir:
        # Renderizar todas las imágenes UML primero
        img_use_case = _render_use_case_diagram(tmp_dir)
        img_seq_pera = _render_sequence_diagram(
            os.path.join(tmp_dir, "uml_seq_pera.png"),
            "Diagrama de Secuencia — Cálculo de Ruta Óptima (PERA)",
            ["Usuario", "MainWindow\n(gui.py)", "Graph\n(graph.py)", "Mapa / Grafo\n(web_map / view)"],
            [
                (0, 1, "1. Selecciona Origen, Destino y Criterio", False),
                (0, 1, "2. Clic en 'Calcular ruta'", False),
                (1, 1, "3. Valida Origen != Destino", False),
                (1, 2, "4. shortest_path() / shortest_path_combined()", False),
                (2, 2, "5. Dijkstra con heapq (filtra active == True)", False),
                (2, 1, "6. Retorna dict {path, 4 magnitudes} o None", True),
                (1, 3, "7. Resalta camino óptimo en Mapa / Grafo", False),
                (1, 0, "8. Muestra resultados o alerta en GUI", True),
            ],
            note_box=(1, 2, 4.9, 2.3, "alt [Criterio Combinada: normalización Min-Max]"),
        )
        img_seq_avl = _render_sequence_diagram(
            os.path.join(tmp_dir, "uml_seq_avl.png"),
            "Diagrama de Secuencia — Inserción Animada y Persistencia (AVL)",
            ["Usuario", "MainWindow\n(gui.py)", "AVLTree\n(avl.py)", "persistence.py", "TreeCanvas\n(60 FPS)"],
            [
                (0, 1, "1. Ingresa clave y presiona 'Insertar'", False),
                (1, 2, "2. insert_with_trace(valor)", False),
                (2, 2, "3. Inserta hoja y rebalancea (LL/RR/LR/RL)", False),
                (2, 1, "4. Retorna lista de pasos (steps)", True),
                (1, 3, "5. save_tree(tree, 'data.json')", False),
                (3, 3, "6. Crea data.json.bak y guarda JSON", False),
                (1, 4, "7. Inicia animación de pasos (QTimer)", False),
                (4, 0, "8. Renderiza rotaciones y balanceo", True),
            ],
            note_box=(2, 2, 5.9, 4.5, "opt [|FB| > 1]"),
        )
        img_state_avl = _render_state_avl_diagram(tmp_dir)
        img_state_pera = _render_state_graph_diagram(tmp_dir)

        # ----------------------------------------------------------------------
        # 1. PORTADA INSTITUCIONAL
        # ----------------------------------------------------------------------
        for _ in range(2):
            doc.add_paragraph()

        p_inst = doc.add_paragraph()
        p_inst.alignment = WD_ALIGN_PARAGRAPH.CENTER
        r = p_inst.add_run("UNIVERSIDAD POPULAR DEL CESAR (UPC)\n")
        r.bold = True
        r.font.size = Pt(18)
        r.font.color.rgb = COLOR_PRIMARY
        r2 = p_inst.add_run("Facultad de Ingeniería y Tecnológicas\nPrograma de Ingeniería de Sistemas\nAsignatura: Estructura de Datos — Tercer Corte")
        r2.font.size = Pt(12.5)
        r2.font.color.rgb = COLOR_MUTED

        for _ in range(2):
            doc.add_paragraph()

        p_title = doc.add_paragraph()
        p_title.alignment = WD_ALIGN_PARAGRAPH.CENTER
        rt = p_title.add_run("ESPECIFICACIÓN TÉCNICA\n")
        rt.bold = True
        rt.font.size = Pt(22)
        rt.font.color.rgb = COLOR_ACCENT
        rst = p_title.add_run(
            "Taller 3: Programa de Aprendizaje de Árboles AVL (PAA)\n"
            "Parcial 3: Planificador Eficiente de Rutas Automotrices (PERA)"
        )
        rst.bold = True
        rst.font.size = Pt(13.5)
        rst.font.color.rgb = COLOR_TEXT

        for _ in range(3):
            doc.add_paragraph()

        p_meta = doc.add_paragraph()
        p_meta.alignment = WD_ALIGN_PARAGRAPH.CENTER
        rm = p_meta.add_run(
            "Integrantes:\n"
            "Esteban Raúl Vergara Jaime — Implementación Python (GUI PyQt6, AVL, Grafos, Dashboard, Mapas)\n"
            "Luis Eduardo Gómez Rosales — Implementación C++ (TUI, Lógica AVL, Persistencia JSON)\n\n"
            "Docente: Ing. Adith Pérez\n\n"
            "Valledupar, Cesar · Diciembre de 2026"
        )
        rm.font.size = Pt(11.5)
        rm.font.color.rgb = COLOR_TEXT

        doc.add_page_break()

        # ----------------------------------------------------------------------
        # 2. INTRODUCCIÓN Y OBJETIVOS
        # ----------------------------------------------------------------------
        _add_heading(doc, "1. Introducción y Objetivos", level=1)
        doc.add_paragraph(
            "El presente documento reúne la especificación técnica de las dos entregas del Tercer Corte "
            "de la asignatura Estructura de Datos en la Universidad Popular del Cesar: el Taller 3 "
            "(Programa de Aprendizaje de Árboles AVL — PAA) y el Parcial 3 (Programa Estadístico y "
            "Planificador de Rutas de Automóviles — PERA). Ambos sistemas combinan la implementación "
            "rigurosa de estructuras de datos no lineales con interfaces interactivas, visualización en "
            "tiempo real, persistencia en archivos JSON con respaldo automático y modo de ejecución "
            "configurable con o sin datos previos."
        )

        _add_heading(doc, "1.1 Objetivos del Proyecto", level=2)
        objectives = [
            "Implementar en Python (PyQt6) y C++17 (TUI) un Árbol Binario de Búsqueda Autobalanceado (AVL) con rotaciones simples/dobles, borrado lógico (active) y recorridos siempre visibles.",
            "Modelar la red carretera colombiana mediante un grafo dirigido ponderado entre 12 capitales (38 aristas dirigidas) con datos reales de distancia, tiempo, peajes y combustible.",
            "Implementar el algoritmo de Dijkstra monocriterio y multicriterio (normalización Min-Max) excluyendo nodos y aristas inactivos.",
            "Proveer analítica descriptiva (media, mediana, máximo, mínimo, desviación estándar), gráficos en Matplotlib y mapas geográficos interactivos con Leaflet/OSRM y Folium.",
            "Garantizar persistencia durable en JSON y arranque seguro con carga previa o en modo vacío.",
        ]
        for obj in objectives:
            doc.add_paragraph(obj, style="List Bullet")

        # ----------------------------------------------------------------------
        # 3. DISEÑO DE LA ESTRUCTURA DE DATOS
        # ----------------------------------------------------------------------
        _add_heading(doc, "2. Diseño de las Estructuras de Datos", level=1)

        _add_heading(doc, "2.1 Taller 3: Árbol AVL (AVLTree / ArbolAVL)", level=2)
        doc.add_paragraph(
            "El árbol AVL garantiza complejidad O(log n) en búsqueda, inserción y eliminación manteniendo "
            "el factor de balance FB(n) = altura(izq) - altura(der) dentro del rango {-1, 0, +1}."
        )
        _add_styled_table(
            doc,
            ["Componente", "Lenguaje / Archivo", "Atributos y Responsabilidad"],
            [
                ["Node / Nodo", "Python (avl.py) / C++ (EV_LG.cpp)", "Almacena clave entera, valor (en C++), punteros left/right (izq/der), height (altura) y estado active (activo)."],
                ["AVLTree / ArbolAVL", "Python (avl.py) / C++ (EV_LG.cpp)", "Administra la raíz y operaciones de inserción, eliminación física, desactivación/activación lógica, búsqueda, modificación y recorridos."],
                ["Rotaciones", "LL, RR, LR, RL", "Restauran el equilibrio cuando |FB| > 1 mediante rotaciones simples a izquierda/derecha o dobles izquierda-derecha / derecha-izquierda."],
                ["Persistencia", "persistence.py / EV_LG.cpp", "Serializa a data.json (Python con respaldo data.json.bak) y datos_avl.json (C++ formato JSON v1 en preorden)."],
            ],
        )

        _add_heading(doc, "2.2 Parcial 3: Grafo Dirigido Ponderado (Graph)", level=2)
        doc.add_paragraph(
            "Implementado en Parcial3_Grafos/python/graph.py mediante una lista de adyacencia sobre "
            "diccionarios hash (self.adj[from_id][to_id]) y un diccionario de nodos (self.cities). "
            "El grafo es dirigido (directed=True) porque el costo de combustible depende del precio de "
            "gasolina vigente en la ciudad de origen (from_id), asumiendo un rendimiento de 35 km/galón."
        )
        _add_styled_table(
            doc,
            ["Elemento", "Campos / Métricas", "Descripción"],
            [
                ["Ciudad (Nodo)", "id, name, department, lat, lon, fuel_price_cop, active", "12 capitales colombianas. El campo active permite simular cierres de nodos sin perder su topología."],
                ["Arista (Ruta)", "distance_km, time_hours, toll_cost_cop, fuel_cost_cop, active", "38 aristas dirigidas (19 corredores bidireccionales) con 4 métricas reales más bandera active."],
                ["Conectividad", "is_connected() (BFS)", "Verifica mediante búsqueda en anchura si los nodos activos forman una red fuertemente conexa."],
                ["Persistencia", "save_graph() / load_from_json()", "Almacena graph_data.json con metadatos y respaldo automático graph_data.json.bak."],
            ],
        )

        # ----------------------------------------------------------------------
        # 4. ESTRATEGIA DE SOLUCIÓN
        # ----------------------------------------------------------------------
        _add_heading(doc, "3. Estrategia de Solución", level=1)

        _add_heading(doc, "3.1 Taller 3: Inserción, Eliminación, Balanceo y Recorridos", level=2)
        doc.add_paragraph(
            "• Inserción y traza paso a paso: En Python, insert_with_trace() captura cada comparación BST, "
            "la inserción de hoja, la detección de desbalance y cada sub-rotación para animar el lienzo "
            "TreeCanvas a 60 FPS con QPainter. En C++, EV_LG.cpp registra las rotaciones en logRotaciones y "
            "anima la consola TUI con pausas de 1 segundo.\n"
            "• Eliminación física vs. Desactivación lógica: La eliminación física sustituye nodos con dos "
            "hijos por su sucesor inorden y rebalancea hacia la raíz. La desactivación lógica cambia active=False "
            "conservando la estructura intacta.\n"
            "• Recorridos: Preorden, Inorden y Postorden se mantienen siempre visibles, identificando claramente "
            "los nodos inactivos."
        )

        _add_heading(doc, "3.2 Parcial 3: Dijkstra (Simple y Combinado) y Datos Reales", level=2)
        doc.add_paragraph(
            "• Dijkstra monocriterio (shortest_path): Usa cola de prioridad (heapq) minimizando uno de los "
            "4 pesos (distance_km, time_hours, toll_cost_cop o fuel_cost_cop), ignorando ciudades o aristas "
            "inactivas y devolviendo simultáneamente los 4 acumulados del camino.\n"
            "• Dijkstra combinado (shortest_path_combined): Aplica normalización Min-Max x_norm = (x - min) / (max - min) "
            "sobre las aristas para ponderar equitativamente (25% por criterio) las cuatro magnitudes.\n"
            "• Datos reales y mapas: Integra distancias/tiempos de Google Maps, peajes de colombiapeajes.com, "
            "precios de gasolina de la Circular CREG 339 de 2026 y trazados reales OSRM (road_geometry.py) "
            "renderizados sobre Leaflet (web_map.py), Matplotlib (graph_view.py) y Folium (dashboard.py)."
        )

        # ----------------------------------------------------------------------
        # 5. DIAGRAMAS UML (IMÁGENES)
        # ----------------------------------------------------------------------
        doc.add_page_break()
        _add_heading(doc, "4. Diagramas UML", level=1)

        _add_heading(doc, "4.1 Diagrama de Casos de Uso", level=2)
        doc.add_paragraph("Representa la interacción del usuario con las operaciones de PAA (AVL), PERA (Grafos) y persistencia.")
        doc.add_picture(img_use_case, width=Inches(6.3))
        doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

        _add_heading(doc, "4.2 Diagramas de Secuencia", level=2)
        doc.add_paragraph("A. Flujo de cálculo de ruta óptima con Dijkstra en PERA (Parcial 3):")
        doc.add_picture(img_seq_pera, width=Inches(6.4))
        doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

        doc.add_paragraph("B. Flujo de inserción animada y persistencia en el Árbol AVL (Taller 3):")
        doc.add_picture(img_seq_avl, width=Inches(6.4))
        doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

        _add_heading(doc, "4.3 Diagramas de Estados", level=2)
        doc.add_paragraph("A. Ciclo de vida de un nodo dentro del Árbol AVL:")
        doc.add_picture(img_state_avl, width=Inches(6.2))
        doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

        doc.add_paragraph("B. Ciclo de vida de una ciudad o ruta en el grafo PERA:")
        doc.add_picture(img_state_pera, width=Inches(6.2))
        doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

        # ----------------------------------------------------------------------
        # 6. GUÍA DE INSTALACIÓN Y EJECUCIÓN
        # ----------------------------------------------------------------------
        _add_heading(doc, "5. Guía Breve de Instalación y Ejecución", level=1)
        doc.add_paragraph(
            "Para instrucciones detalladas de dependencias, compilación y persistencia, consulte el "
            "archivo README.md correspondiente dentro de cada carpeta de código:"
        )
        _add_styled_table(
            doc,
            ["Módulo", "Guía Local", "Comando Principal"],
            [
                ["Taller 3 — Python (PAA)", "Taller3_AVL/python/README.md", "python Taller3_AVL/python/main.py"],
                ["Taller 3 — C++ (EV_LG)", "Taller3_AVL/cpp/README.md", "g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp && .\\EV_LG.exe"],
                ["Parcial 3 — Python (PERA)", "Parcial3_Grafos/python/README.md", "python Parcial3_Grafos/python/Parcial_3_XX.py"],
                ["Parcial 3 — C++ (PERA)", "Parcial3_Grafos/cpp/README.md", "Carpeta reservada para compilación g++ -std=c++17"],
            ],
        )

        # ----------------------------------------------------------------------
        # 7. REFERENCIAS Y FUENTES
        # ----------------------------------------------------------------------
        _add_heading(doc, "6. Referencias y Fuentes", level=1)
        refs = [
            "Google Maps — Consulta de distancias terrestres (km) y tiempos estimados de viaje en hora valle.",
            "Colombia Peajes (https://www.colombiapeajes.com) — Tarifas vigentes de peajes por corredor nacional (2026).",
            "CREG (Comisión de Regulación de Energía y Gas) — Circular 339 de 2026, precios de gasolina corriente por capital.",
            "OpenStreetMap & OSRM (https://router.project-osrm.org) — Coordenadas geográficas y geometrías reales de carreteras.",
            "Documentación oficial de PyQt6, Matplotlib, Folium, Leaflet y python-docx.",
        ]
        for ref in refs:
            doc.add_paragraph(ref, style="List Bullet")

        doc.save(output_docx)


if __name__ == "__main__":
    base_dir = os.path.dirname(os.path.abspath(__file__))
    out_file = os.path.join(base_dir, "Taller3_y_Parcial3_Especificacion_Tecnica.docx")
    build_document(out_file)
    print(f"Documento generado exitosamente: {out_file}")
