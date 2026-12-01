# PERA en C++

Programa de consola del Programa Estadístico de Rutas de Automóviles (PERA), escrito en C++17. Incluye persistencia JSON, CRUD para ciudades y aristas, cálculo de rutas óptimas y estadísticas descriptivas.

## Compilar programa principal

Desde esta carpeta, ejecuta:

```sh
g++ -std=c++17 -Wall -Wextra -o Parcial_3_LG.exe Parcial_3_LG.cpp grafo.cpp
```

## Ejecutar en Windows

Desde esta carpeta, ejecuta:

```powershell
.\Parcial_3_LG.exe
```

## Compilar y ejecutar pruebas CRUD

```sh
g++ -std=c++17 -Wall -Wextra -o test_crud.exe test_crud.cpp grafo.cpp
.\test_crud.exe
```

## Persistencia

El programa usa `data/graph_data.json` como archivo JSON por defecto. La opción 1 intenta cargar ese archivo y permite ingresar una ruta alternativa si no puede cargarlo. Al salir, si el grafo contiene nodos, pregunta si desea guardar los cambios en `data/graph_data.json`. El diagnóstico de round-trip del programa principal está disponible con la opción oculta `99`.

## Gestión de datos (CRUD)

Desde la opción 3 se pueden ingresar, eliminar, activar/desactivar, modificar y listar ciudades y aristas. Las eliminaciones piden confirmación. Eliminar una ciudad con aristas activas asociadas está bloqueado; si solo tiene aristas inactivas, estas también se eliminan.

## Cálculo de rutas (Dijkstra)

La opción 4 calcula rutas sobre nodos y aristas activos, respetando la dirección de cada conexión. Permite optimizar por menor distancia, menor tiempo, menor costo en peajes, menor costo en combustible o menor costo total (peajes más combustible). El resultado muestra la secuencia de ciudades y las métricas acumuladas reales del trayecto.

## Estadísticas descriptivas

La opción 5 presenta los totales de ciudades y aristas activas/inactivas; mínimo, máximo, media, mediana y suma de distancia, tiempo, peajes y combustible para las aristas activas; las cinco rutas con mayor distancia y costo total; y los grados de entrada y salida de cada ciudad activa, con los tres mayores grados de salida marcados como hubs.
