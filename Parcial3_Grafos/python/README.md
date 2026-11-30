# PERA — Planificador Eficiente de Rutas Automotrices (Python)

Aplicación de escritorio en **Python + PyQt6** que modela la red terrestre entre **12 capitales de Colombia** (**38 aristas dirigidas**) con **Dijkstra** monocriterio (`Distancia`, `Tiempo`, `Peajes`, `Combustible`) y **Combinado** (Min-Max), gestión CRUD, dashboard estadístico con **Matplotlib** y mapas interactivos (**Leaflet/OSRM** y **Folium**).

## Requisitos previos

- **Python 3.10** o superior.
- Entorno virtual (`.venv`) activo.
- Librerías declaradas en `requirements.txt`: `matplotlib>=3.8`, `folium>=0.15`, `PyQt6>=6.5`, `PyQt6-WebEngine>=6.5`.

## Instalación

Desde la raíz del repositorio (`Estructura3corte`):

```powershell
.\.venv\Scripts\Activate.ps1
pip install -r Parcial3_Grafos/python/requirements.txt
```

## Ejecución

```powershell
# Iniciar la aplicación principal (GUI PyQt6)
python Parcial3_Grafos/python/Parcial_3_XX.py

# Pruebas unitarias del grafo y Dijkstra en consola (opcional)
python Parcial3_Grafos/python/graph.py

# Precalcular caché de geometrías de carreteras desde OSRM (opcional)
python Parcial3_Grafos/python/road_geometry.py
```

En la pestaña **Dashboard** se genera el mapa interactivo con **Folium** embebido en `QWebEngineView` junto a la tabla de estadísticas descriptivas y los gráficos en **Matplotlib**. En la pestaña **Rutas** se puede alternar entre el **Mapa real** (Leaflet + OSRM) y el **Grafo** esquemático (Matplotlib).

## Persistencia

- Ciudades, tarifas CREG de combustible, aristas y banderas `active` se persisten en **`Parcial3_Grafos/python/graph_data.json`** (generando respaldo `.bak` automático en cada guardado).
- Si `graph_data.json` no existe al arrancar, el sistema advierte e inicia en modo vacío editable desde la pestaña **Gestión**.
- Los trazados viales descargados de OSRM se almacenan en caché dentro de **`Parcial3_Grafos/python/road_geometry.json`**.
