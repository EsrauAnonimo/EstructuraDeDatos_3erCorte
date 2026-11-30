# Taller 3: Programa de Aprendizaje de Árboles (AVL) - C++

**Integrantes:** E.V. y L.G.

## Descripción

Programa interactivo de consola para aprender y explorar árboles AVL. Permite observar cómo cambian la estructura, los factores de balance y los recorridos al insertar, eliminar o modificar claves.

## Requisitos

- `g++` con soporte para C++17.
- Windows, Linux o macOS.
- Una terminal compatible con posicionamiento del cursor. Se recomienda un tamaño de 120 × 30 caracteres o superior para ver todo el panel.

## Compilación y ejecución

Ejecuta los comandos desde esta carpeta (`Taller3_AVL/cpp/`), donde se encuentra `EV_LG.cpp`.

### Windows (PowerShell)

```powershell
g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp
.\EV_LG.exe
```

### Linux o macOS

```bash
g++ -std=c++17 -Wall -Wextra -o EV_LG EV_LG.cpp
./EV_LG
```

Al iniciar, el programa pregunta si deseas cargar los datos existentes. El archivo `datos_avl.json` se lee y se guarda en el directorio de trabajo actual; por eso conviene ejecutar el programa desde esta carpeta.

## Características principales

- Menú interactivo con las operaciones del árbol y salida: insertar, eliminar, desactivar, activar, buscar, modificar, guardar, cargar, limpiar el log y salir.
- Visualización lateral del árbol con factores de balance y ramas identificadas.
- Recorridos preorden, inorden y postorden siempre visibles; las claves inactivas aparecen entre corchetes.
- Animación de las rotaciones nuevas, resaltadas paso a paso.
- Persistencia JSON para guardar y cargar el árbol, incluidos los nodos inactivos.
- Borrado lógico mediante las operaciones de desactivar y activar.

## Formato de `datos_avl.json`

El archivo contiene la versión del formato y un arreglo de nodos guardados en preorden. Cada nodo conserva su clave, valor y estado:

```json
{
  "version": 1,
  "nodos": [
    {"clave": 30, "valor": "raiz", "activo": true},
    {"clave": 20, "valor": "nodo izquierdo", "activo": false},
    {"clave": 40, "valor": "nodo derecho", "activo": true}
  ]
}
```

## Relación con la versión Python

Este proyecto es la contraparte en C++ del programa ubicado en [`../python/`](../python/).
