# Estructura de Datos — Tercer Corte (Taller 3 & Parcial 3)

<div align="center">

**Universidad Popular del Cesar (UPC)**  
Facultad de Ingeniería y Tecnológicas · Ingeniería de Sistemas  
**Asignatura:** Estructura de Datos · **Docente:** Ing. Adith Pérez  
**Corte:** Tercer Corte · **Fecha:** Diciembre 2026

</div>

---

## Integrantes

| Integrante | Rol y Responsabilidades |
|---|---|
| **Esteban Raúl Vergara Jaime** | Python (GUI PyQt6, Árbol AVL animado, Grafos PERA, Dashboard Matplotlib, Mapas Folium/OSRM, Documentación) |
| **Luis Eduardo Gómez Rosales** | C++ (Lógica AVL en consola TUI, Persistencia JSON manual, Documentación técnica) |

---

## Resumen del Proyecto

Este repositorio centraliza las dos entregas correspondientes al **Tercer Corte** de la asignatura **Estructura de Datos**:

1. **Taller 3 — Programa de Aprendizaje de Árboles (PAA):**  
   Herramienta educativa interactiva sobre **Árboles Binarios de Búsqueda Balanceados (AVL)**. Implementa inserción con traza animada paso a paso, rotaciones simples (`LL`, `RR`) y dobles (`LR`, `RL`), búsqueda, eliminación física, desactivación/activación lógica (`active`), modificación de claves, recorridos (`Preorden`, `Inorden`, `Postorden`) y persistencia en JSON. Cuenta con interfaz gráfica en **Python (PyQt6)** con lienzo a 60 FPS e interfaz de consola TUI en **C++17**.

2. **Parcial 3 — Planificador Eficiente de Rutas de Automóviles (PERA):**  
   Sistema de planificación y análisis estadístico de rutas terrestres sobre un **Grafo Dirigido Ponderado** con datos reales de **12 capitales de Colombia** y **38 aristas dirigidas** (19 tramos bidireccionales). Calcula rutas óptimas mediante el **algoritmo de Dijkstra** optimizando criterios individuales (**Distancia**, **Tiempo**, **Peajes**, **Combustible**) o un criterio **Combinado** (normalización Min-Max). Incluye gestión CRUD de nodos y aristas, persistencia JSON con respaldo automático, estadísticas descriptivas, gráficos en **Matplotlib** y visualización geográfica interactiva con **Leaflet/OSRM** y **Folium**.

---

## Estructura del Repositorio

```text
EstructuraDeDatos_3erCorte/
├── README.md                          # Documentación general del repositorio
├── .gitignore                         # Reglas de exclusión de temporales y cachés
├── docs/
│   ├── especificacion_tecnica.md                        # Documento Técnico (Markdown + Mermaid)
│   ├── generar_doc.py                                   # Script generador del documento Word
│   └── Taller3_y_Parcial3_Especificacion_Tecnica.docx   # Documento Técnico oficial en Word (.docx)
├── Taller3_AVL/                       # Entrega 1: Árboles AVL (PAA)
│   ├── python/
│   │   ├── README.md                  # Guía específica AVL en Python
│   │   ├── main.py                    # Punto de entrada PyQt6 (carga con/sin datos)
│   │   ├── avl.py                     # Estructura AVLTree, Node, rotaciones y trazas
│   │   ├── gui.py                     # Ventana principal y controles interactivos
│   │   ├── tree_canvas.py             # Lienzo QPainter a 60 FPS para animaciones
│   │   ├── persistence.py             # Persistencia JSON y respaldos .bak
│   │   ├── styles.py                  # Paleta de colores y estilos QSS
│   │   ├── requirements.txt           # Dependencias Python (PyQt6)
│   │   └── data.json                  # Archivo de datos persistidos (generado en ejecución)
│   ├── cpp/
│   │   ├── README.md                  # Guía específica AVL en C++
│   │   ├── EV_LG.cpp                  # Implementación completa AVL + TUI en C++17
│   │   ├── Makefile                   # Reglas de compilación y ejecución
│   │   └── datos_avl.json             # Archivo de persistencia JSON v1 para C++
│   └── docs/                          # Carpeta para entregables Word/PDF del Taller 3
└── Parcial3_Grafos/                   # Entrega 2: Grafos PERA
    ├── python/
    │   ├── README.md                  # Guía específica PERA en Python
    │   ├── Parcial_3_XX.py            # Punto de entrada PyQt6 (modo con/sin datos)
    │   ├── graph.py                   # Grafo dirigido, Dijkstra simple/combinado y JSON
    │   ├── gui.py                     # Interfaz principal (Rutas, Gestión, Dashboard)
    │   ├── graph_view.py              # Vista esquemática del grafo en Matplotlib
    │   ├── web_map.py                 # Mapa real interactivo (Leaflet + QWebChannel)
    │   ├── road_geometry.py           # Descarga/caché de rutas reales desde OSRM
    │   ├── road_geometry.json         # Caché local de geometrías de carreteras
    │   ├── road_map.html              # Plantilla HTML del mapa interactivo Leaflet
    │   ├── dashboard.py               # KPIs, estadísticas, gráficos y mapa Folium
    │   ├── widgets.py                 # Tarjetas y componentes reutilizables de UI
    │   ├── icons.py                   # Íconos vectoriales de la interfaz
    │   ├── styles.py                  # Paleta de colores y QSS de PERA
    │   ├── graph_data.json            # Base de datos real (12 ciudades, 38 aristas)
    │   └── requirements.txt           # Dependencias Python (PyQt6, WebEngine, etc.)
    ├── cpp/
    │   └── README.md                  # Guía e instrucciones C++ (carpeta reservada)
    └── docs/                          # Carpeta para entregables Word/PDF del Parcial 3
```

---

## Estructuras de Datos Implementadas

| Proyecto | Estructura | Lenguaje(s) | Operaciones y Características Clave |
|---|---|---|---|
| **Taller 3 (PAA)** | **Árbol AVL** (`AVLTree` / `ArbolAVL`) | Python (PyQt6) y C++17 (TUI) | Inserción balanceada, rotaciones `LL`/`RR`/`LR`/`RL`, búsqueda, eliminación física, desactivación/activación lógica (`active`), modificación de claves, recorridos (`Preorden`, `Inorden`, `Postorden`), registro/animación de rotaciones y persistencia JSON. |
| **Parcial 3 (PERA)** | **Grafo Dirigido Ponderado** (`Graph`) | Python (PyQt6) | Lista de adyacencia sobre diccionarios, 4 métricas por arista (`distance_km`, `time_hours`, `toll_cost_cop`, `fuel_cost_cop`), banderas `active` en nodos y aristas, conectividad BFS (`is_connected`), Dijkstra simple y combinado (Min-Max), CRUD completo, Dashboard estadístico y mapas interactivos. |

---

## Guía de Inicio Rápido

> Para detalles específicos por módulo consulta los READMEs locales:  
> [Taller 3 Python](Taller3_AVL/python/README.md) · [Taller 3 C++](Taller3_AVL/cpp/README.md) · [Parcial 3 Python](Parcial3_Grafos/python/README.md) · [Parcial 3 C++](Parcial3_Grafos/cpp/README.md)

### 1. Preparar entorno virtual de Python (Windows PowerShell)

Desde la raíz del repositorio:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
```

### 2. Ejecutar Taller 3 — Árboles AVL

#### Versión Python (GUI PyQt6)
```powershell
pip install -r Taller3_AVL/python/requirements.txt
python Taller3_AVL/python/main.py
```
> **Modo con/sin datos:** Al abrir la aplicación, un cuadro de diálogo pregunta si se desea cargar el árbol desde `data.json` o iniciar con un árbol vacío.

#### Versión C++ (Consola TUI)
Desde la carpeta `Taller3_AVL/cpp/`:

```powershell
cd Taller3_AVL/cpp
g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp
.\EV_LG.exe
```
*(En Linux/macOS también puede usarse `make run` mediante el `Makefile` incluido).*  
> **Modo con/sin datos:** Al iniciar en consola, el programa pregunta (`s`/`n`) si se desea cargar `datos_avl.json` del directorio actual.

### 3. Ejecutar Parcial 3 — Grafos PERA (Python)

Desde la raíz del repositorio (con `.venv` activo):

```powershell
pip install -r Parcial3_Grafos/python/requirements.txt
python Parcial3_Grafos/python/Parcial_3_XX.py
```

Comandos auxiliares opcionales:
```powershell
# Ejecutar pruebas unitarias del grafo y Dijkstra en consola
python Parcial3_Grafos/python/graph.py

# Precalcular/actualizar caché de geometrías viales reales desde OSRM
python Parcial3_Grafos/python/road_geometry.py
```
> **Modo con/sin datos:** Si `graph_data.json` está presente, carga las 12 capitales y 38 aristas automáticamente; si no existe, la aplicación muestra un aviso e inicia con un grafo vacío editable desde la pestaña **Gestión**.

---

## Persistencia de Datos

| Módulo | Archivo Principal | Respaldo / Caché | Comportamiento |
|---|---|---|---|
| **Taller 3 (Python)** | `Taller3_AVL/python/data.json` | `data.json.bak` | Guarda la estructura exacta del árbol (claves, alturas, estado `active`) y metadatos en cada operación. |
| **Taller 3 (C++)** | `Taller3_AVL/cpp/datos_avl.json` | N/A | Formato JSON v1 en preorden con clave, valor de texto y estado `activo` (serialización manual sin librerías externas). |
| **Parcial 3 (Python)** | `Parcial3_Grafos/python/graph_data.json` | `graph_data.json.bak` y `road_geometry.json` | Guarda ciudades, aristas, tarifas CREG y estados `active` tras cada cambio CRUD; `road_geometry.json` almacena las rutas reales de OSRM para uso offline. |

---

## Documentación Técnica (Especificación y UML)

- **Documento Oficial en Word (`.docx` con diagramas UML embebidos):**  
  [`docs/Taller3_y_Parcial3_Especificacion_Tecnica.docx`](docs/Taller3_y_Parcial3_Especificacion_Tecnica.docx) *(generado con [`docs/generar_doc.py`](docs/generar_doc.py))*.
- **Especificación Técnica Unificada (Markdown + Diagramas UML en Mermaid):**  
  [`docs/especificacion_tecnica.md`](docs/especificacion_tecnica.md).

---

## Videos de Sustentación (YouTube)

- **Taller 3 — Árboles AVL (Python + C++):** `[PEGAR ENLACE AQUÍ]`
- **Parcial 3 — Grafos PERA (Python):** `[PEGAR ENLACE AQUÍ]`
