# PERA — Planificador Eficiente de Rutas Automotrices (C++)

Módulo reservado para la implementación en **C++17** del sistema de grafos dirigidos y algoritmo de Dijkstra para **PERA** *(actualmente pendiente de carga de código fuente `.cpp` en esta carpeta)*.

## Requisitos previos

- Compilador **`g++`** con soporte para **C++17**.
- **Sin dependencias externas:** solo biblioteca estándar de C++17 (análogo al diseño modular implementado en `Taller3_AVL/cpp/EV_LG.cpp`).

## Compilación

Una vez agregado el archivo fuente (por ejemplo, `PERA_LG.cpp`) en `Parcial3_Grafos/cpp/`:

```powershell
# Windows (PowerShell)
g++ -std=c++17 -Wall -Wextra -o PERA_LG.exe PERA_LG.cpp
```

```bash
# Linux / macOS
g++ -std=c++17 -Wall -Wextra -o PERA_LG PERA_LG.cpp
```

## Ejecución

```powershell
# Windows (PowerShell)
.\PERA_LG.exe
```

```bash
# Linux / macOS
./PERA_LG
```

## Persistencia

- El formato compartido del proyecto para almacenar ciudades (`id`, `name`, `department`, `lat`, `lon`, `fuel_price_cop`, `active`) y aristas dirigidas (`distance_km`, `time_hours`, `toll_cost_cop`, `fuel_cost_cop`, `active`) es JSON compatible con **`Parcial3_Grafos/python/graph_data.json`**.
