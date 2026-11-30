# PAA — Árboles AVL (C++)

Implementación interactiva en consola (**TUI**) de un **Árbol AVL** (`ArbolAVL` y `Nodo` en `EV_LG.cpp`) con visualización lateral del árbol, factores de balance, recorridos siempre visibles, animación de rotaciones (`LL`, `RR`, `LR`, `RL`) y borrado lógico.

## Requisitos previos

- Compilador **`g++`** con soporte para el estándar **C++17**.
- **Sin dependencias externas:** utiliza exclusivamente la biblioteca estándar de C++17 (con soporte para la API de consola de Windows y secuencias ANSI en Linux/macOS).
- Terminal compatible con posicionamiento del cursor (recomendado `120 x 30` caracteres o superior).

## Compilación

Ejecuta desde la carpeta `Taller3_AVL/cpp/`:

```powershell
# Windows (PowerShell)
g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp
```

```bash
# Linux / macOS (también disponible con 'make build')
g++ -std=c++17 -Wall -Wextra -o EV_LG EV_LG.cpp
```

## Ejecución

```powershell
# Windows (PowerShell)
.\EV_LG.exe
```

```bash
# Linux / macOS (también disponible con 'make run')
./EV_LG
```

Al iniciar, responde `s` para cargar los datos de `datos_avl.json` o `n` para iniciar sin datos previos.

## Persistencia

- El estado del árbol se lee y guarda en **`Taller3_AVL/cpp/datos_avl.json`** utilizando formato **JSON versión 1** (`{"version": 1, "nodos": [...]}`) serializado manualmente en preorden, conservando `clave`, `valor` y estado `activo`.
