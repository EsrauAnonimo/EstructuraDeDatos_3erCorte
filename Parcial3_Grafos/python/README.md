# PERA - Planificador Eficiente de Rutas Automotrices (Parcial 3)

Módulo en Python para la planificación y optimización multicriterio de rutas terrestres entre las principales 12 capitales de Colombia.

## Descripción

El sistema modela una red vial como un grafo dirigido ponderado donde cada arista cuenta con atributos reales y actualizados a noviembre de 2026:
- **Distancia** (`distance_km`): Kilómetros de ruta (Google Maps).
- **Tiempo** (`time_hours`): Horas de viaje estimadas en hora valle.
- **Peaje** (`toll_cost_cop`): Costo total de peajes en pesos colombianos.
- **Combustible** (`fuel_cost_cop`): Costo calculado según el precio oficial de gasolina corriente por ciudad de origen (Circular CREG 339 de 2026) y un rendimiento estimado de 35 km/galón.

Permite encontrar rutas mínimas mediante el algoritmo de **Dijkstra** para criterios individuales o mediante un **criterio combinado** con normalización min-max, además de soportar la activación y desactivación de ciudades (para simular cierres viales o bloqueos).

## Instalación de dependencias

Asegúrese de contar con el entorno virtual activo:

```powershell
.\.venv\Scripts\Activate.ps1
pip install -r Parcial3_Grafos/python/requirements.txt
```

## Ejecución de pruebas

Para verificar el correcto funcionamiento del modelo de grafos y Dijkstra:

```powershell
python Parcial3_Grafos/python/graph.py
```

o desde la carpeta `Parcial3_Grafos/python`:

```powershell
cd Parcial3_Grafos/python
python graph.py
```

## Mapa real de la red

En la pestaña **Rutas** puedes elegir entre dos vistas:

- **Mapa real**: el grafo se dibuja sobre un mapa de Colombia. Usa Leaflet con mosaicos de Esri (vistas Mapa, Claro, Satélite, Relieve y Oscuro) y **no necesita clave de API**. Cada arista sigue la carretera real y la ruta de Dijkstra se resalta en azul, con origen (A) y destino (B). Clic izquierdo en una ciudad: origen. Clic derecho: destino.
- **Grafo**: la vista esquemática de nodos y aristas hecha con matplotlib.

El trazado de cada carretera viene de OSRM (OpenStreetMap) y se guarda en `road_geometry.json`, así que no se consulta internet cada vez. Si agregas una ciudad o una conexión, el trazado nuevo se descarga solo, en segundo plano. Para recalcular a mano los tramos que falten:

```powershell
python Parcial3_Grafos/python/road_geometry.py
```

El mapa real necesita conexión a internet. Sin conexión, la aplicación pasa sola a la vista **Grafo**.
