# PAA — Árboles AVL (Python)

Aplicación de escritorio en **Python + PyQt6** para el aprendizaje interactivo de **Árboles AVL** (`AVLTree`, rotaciones `LL`, `RR`, `LR`, `RL`, borrado lógico con `active`, búsqueda, eliminación física y animaciones a 60 FPS sobre lienzo `QPainter` en `tree_canvas.py`).

## Requisitos previos

- **Python 3.10** o superior.
- Entorno virtual (`.venv`) en la raíz del repositorio.
- Dependencias Python declaradas en `requirements.txt`: `PyQt6>=6.5.0`. *(La visualización actual utiliza `QPainter` nativo en `tree_canvas.py`; no requiere instalar binarios de Graphviz).*

## Instalación

Desde la raíz del repositorio (`Estructura3corte`):

```powershell
.\.venv\Scripts\Activate.ps1
pip install -r Taller3_AVL/python/requirements.txt
```

## Ejecución

Desde la raíz del repositorio (con `.venv` activo):

```powershell
python Taller3_AVL/python/main.py
```

Al iniciar, un cuadro de diálogo permite elegir entre cargar los datos existentes o comenzar con un árbol vacío.

## Persistencia

- Los nodos, alturas y su estado lógico (`active`) se guardan en **`Taller3_AVL/python/data.json`** mediante `persistence.py`.
- Antes de sobrescribir el archivo principal, se genera automáticamente una copia de respaldo en `data.json.bak` (ignorada en Git).
