# Especificación Técnica — Estructuras de Datos (3er Corte)

<div align="center">

**Universidad Popular del Cesar (UPC)**  
Facultad de Ingeniería y Tecnológicas · Programa de Ingeniería de Sistemas  
**Asignatura:** Estructura de Datos  
**Docente:** Ing. Adith Pérez  

**Proyectos:**  
1. **Taller 3:** Programa de Aprendizaje de Árboles AVL (**PAA**) — Python y C++  
2. **Parcial 3:** Programa Estadístico y Planificador de Rutas de Automóviles (**PERA**) — Python  

**Integrantes:**  
Esteban Raúl Vergara Jaime (Python, GUI, Grafos, Dashboard, Documentación)  
Luis Eduardo Gómez Rosales (C++, Lógica AVL, Persistencia JSON, Documentación)  

**Fecha:** Diciembre de 2026

</div>

---

## 1. Introducción y Objetivos

### 1.1 Introducción
El presente documento consolida la especificación técnica de las dos soluciones desarrolladas para el Tercer Corte de la asignatura **Estructura de Datos**. Ambos proyectos aplican estructuras no lineales fundamentales en ciencias de la computación —**Árboles Binarios de Búsqueda Autobalanceados (AVL)** y **Grafos Dirigidos Ponderados**— acompañadas de interfaces interactivas, persistencia en archivos JSON y validación estricta de integridad.

### 1.2 Objetivos
- **Objetivo General:** Diseñar, implementar y documentar soluciones interactivas en Python y C++ que demuestren el funcionamiento interno, el rendimiento algorítmico y la persistencia de Árboles AVL y Grafos Dirigidos.
- **Objetivos Específicos — Taller 3 (PAA):**
  - Implementar la estructura `AVLTree` (Python) y `ArbolAVL` (C++) garantizando el invariante de balance tras cada inserción y eliminación física.
  - Incorporar **borrado lógico** mediante un atributo booleano (`active` / `activo`) que mantenga el nodo en memoria sin romper la topología del árbol.
  - Visualizar dinámicamente las rotaciones (`LL`, `RR`, `LR`, `RL`), factores de balance y recorridos (`Preorden`, `Inorden`, `Postorden`).
- **Objetivos Específicos — Parcial 3 (PERA):**
  - Modelar la red terrestre nacional entre **12 capitales de Colombia** (**38 aristas dirigidas**) con datos reales de distancia, tiempo, peajes y combustible.
  - Implementar el algoritmo de **Dijkstra** tanto para optimización monocriterio como multicriterio (combinada con normalización Min-Max), respetando nodos y aristas inactivos.
  - Proveer un tablero analítico con estadísticas descriptivas, gráficos en Matplotlib y visualización geográfica interactiva mediante **Leaflet/OSRM** y **Folium**.
- **Soporte de Ejecución:** Garantizar en ambos sistemas la **persistencia en archivo JSON** y el **inicio configurable con o sin datos previos**.

---

## 2. Diseño de la Estructura de Datos

### 2.1 Taller 3: Árbol AVL (`AVLTree` / `ArbolAVL`)

#### Representación del Nodo
Cada nodo almacena la información clave, las referencias a sus subárboles, su altura para cálculo en $O(1)$ y su estado lógico:
- **Python (`Taller3_AVL/python/avl.py`):** Clase `Node` con atributos `value` (entero), `left`, `right`, `height` (inicializado en `1`) y `active` (booleano, `True` por defecto).
- **C++ (`Taller3_AVL/cpp/EV_LG.cpp`):** Estructura `Nodo` con campos `clave` (`int`), `valor` (`std::string`), `activo` (`bool`), `altura` (`int`), `izq` (`Nodo*`) y `der` (`Nodo*`).

#### Factor de Balance y Rotaciones
El factor de balance (`FB`) de un nodo se define como la diferencia entre la altura de su subárbol izquierdo y su subárbol derecho:

$$\text{FB}(n) = \text{altura}(n.\text{izq}) - \text{altura}(n.\text{der})$$

Un árbol AVL se mantiene equilibrado siempre que $\text{FB}(n) \in \{-1, 0, 1\}$ para todo nodo $n$. Cuando $|\text{FB}(n)| > 1$, se ejecuta una de las cuatro rotaciones de rebalanceo:

| Desbalance | Condición | Tipo de Rotación | Acción |
|---|---|---|---|
| **LL (Izquierda-Izquierda)** | $\text{FB}(n) > 1$ y $\text{FB}(n.\text{izq}) \ge 0$ | Simple a la derecha | `_rotate_right(n)` / `rotarDerecha(n)` |
| **RR (Derecha-Derecha)** | $\text{FB}(n) < -1$ y $\text{FB}(n.\text{der}) \le 0$ | Simple a la izquierda | `_rotate_left(n)` / `rotarIzquierda(n)` |
| **LR (Izquierda-Derecha)** | $\text{FB}(n) > 1$ y $\text{FB}(n.\text{izq}) < 0$ | Doble (izq-der) | Rotación izquierda en hijo izquierdo + rotación derecha en $n$ |
| **RL (Derecha-Izquierda)** | $\text{FB}(n) < -1$ y $\text{FB}(n.\text{der}) > 0$ | Doble (der-izq) | Rotación derecha en hijo derecho + rotación izquierda en $n$ |

#### Borrado Lógico (`active` / `activo`)
A diferencia de la eliminación física (que retira el nodo del árbol y dispara rebalanceo), la operación de **desactivar** cambia `active = False` sin alterar enlaces ni alturas. Los recorridos incluyen estos nodos marcándolos visualmente como inactivos, mientras que la búsqueda los reporta según su estado o los excluye si no están activos.

---

### 2.2 Parcial 3: Grafo Dirigido Ponderado (`Graph`)

#### Representación en Memoria
Implementado en `Parcial3_Grafos/python/graph.py` mediante una **lista de adyacencia basada en diccionarios hash** (`collections.defaultdict(dict)`), logrando acceso y modificación de aristas en $O(1)$ promedio:
- **`self.cities` (`dict[str, dict]`):** Almacena cada vértice indexado por su código IATA/ciudad (`id`, `name`, `department`, `lat`, `lon`, `fuel_price_cop`, `active`).
- **`self.adj` (`dict[str, dict[str, dict]]`):** Mapea `from_id -> to_id -> edge_data`.

#### Modelo Dirigido y las 4 Métricas
El grafo es **dirigido** (`directed=True`), compuesto por **12 capitales colombianas** y **38 aristas dirigidas** (19 corredores bidireccionales). El modelo dirigido es necesario porque el costo de combustible depende del precio vigente en la **ciudad de origen** (`from_id`):

$$\text{fuel\_cost\_cop}(u \to v) = \text{round}\left(\frac{\text{distance\_km}}{35} \times \text{fuel\_price\_cop}(u),\, 2\right)$$

Cada arista encapsula las **4 métricas principales** y metadatos operativos:
1. `distance_km` (`float`): Distancia terrestre en kilómetros.
2. `time_hours` (`float`): Tiempo estimado de recorrido en horas.
3. `toll_cost_cop` (`float`): Suma total de peajes en pesos colombianos (COP).
4. `fuel_cost_cop` (`float`): Costo estimado de combustible en COP (rendimiento supuesto de `35 km/galón`).
5. **Control y auditoría:** `active` (`bool`), `category`, `validated`, `source`, `researcher`.

---

## 3. Estrategia de Solución

### 3.1 Taller 3: Operaciones y Visualización AVL
- **Inserción y traza paso a paso:** En Python, `insert_with_trace()` registra cada comparación (`visit`), la inserción de la hoja (`insert_leaf`), la detección de desbalance (`imbalance`) y cada etapa de las rotaciones simples o dobles (`rotate`). Esto alimenta a `TreeCanvas` (`tree_canvas.py`), que interpola posiciones con `QPainter` a 60 FPS. En C++ (`EV_LG.cpp`), `ArbolAVL` registra las rotaciones en `logRotaciones` y anima la pantalla TUI en consola mediante `gotoxy` / secuencias ANSI.
- **Eliminación física:** Si el nodo a eliminar tiene dos hijos, se reemplaza por su **sucesor inorden** (mínimo del subárbol derecho) y se rebalancea desde el punto de extracción hasta la raíz.
- **Recorridos:** Implementación recursiva de **Preorden** (Raíz-Izq-Der), **Inorden** (Izq-Raíz-Der) y **Postorden** (Izq-Der-Raíz), indicando el estado activo/inactivo de cada clave.
- **Persistencia:** Python guarda el árbol jerárquicamente en `data.json` mediante `persistence.py` (con respaldo `.bak`); C++ serializa en preorden dentro de `datos_avl.json` usando formato JSON v1 sin dependencias externas.

### 3.2 Parcial 3: Algoritmos de Rutas, Datos Reales y Analítica
- **Dijkstra Monocriterio (`shortest_path`):** Utiliza una cola de prioridad (`heapq`) para expandir siempre el nodo no visitado de menor costo acumulado según el peso seleccionado (`distance_km`, `time_hours`, `toll_cost_cop` o `fuel_cost_cop`). Omite cualquier ciudad con `active == False` y cualquier arista con `active == False`. Al alcanzar el destino, acumula y devuelve las **cuatro magnitudes simultáneamente**.
- **Dijkstra Combinado (`shortest_path_combined`):** Normaliza cada criterio en el rango $[0, 1]$ mediante **normalización Min-Max** sobre todas las aristas:
  $$x_{\text{norm}} = \frac{x - x_{\min}}{x_{\max} - x_{\min}}$$
  Luego calcula el peso compuesto ponderado (por defecto $0.25$ para cada una de las 4 métricas) y ejecuta Dijkstra sobre ese costo normalizado.
- **Verificación de Conectividad (`is_connected`):** Ejecuta **BFS** (`collections.deque`) desde cada nodo activo para garantizar conectividad fuerte sobre los vértices activos. Ante operaciones CRUD en la pestaña **Gestión**, si el grafo queda desconectado se emite una advertencia no bloqueante (`QMessageBox.warning`).
- **Carga de Datos Reales y Visualización Dual:**
  - Los datos iniciales se cargan desde `graph_data.json` (distancias y tiempos de Google Maps, peajes de colombiapeajes.com, precios de combustible de la Circular CREG 339 de 2026 y coordenadas de OpenStreetMap).
  - La pestaña **Rutas** ofrece dos vistas sincronizadas: un **mapa real interactivo** con Leaflet + `QWebEngineView` (`web_map.py`) que dibuja las carreteras reales obtenidas vía OSRM (`road_geometry.py` con caché en `road_geometry.json`), y un **esquema topológico** en Matplotlib (`graph_view.py`).
  - La pestaña **Dashboard** (`dashboard.py`) recalcula bajo demanda (mediante flags *dirty*) la tabla de estadísticas descriptivas (media, mediana, máximo, mínimo, desviación estándar), un histograma de distancias, diagramas de barras ordenados de peajes y combustible, dispersión tiempo vs. distancia y un mapa interactivo adicional en **Folium**.

---

## 4. Diagramas UML

### 4.1 Diagrama de Casos de Uso (PAA & PERA)

```mermaid
flowchart LR
    Usuario(["👤 Usuario"])
    Sistema(["🖥️ Sistema (PAA / PERA)"])

    subgraph S ["Módulos del Sistema - 3er Corte"]
        direction TB
        subgraph AVL ["Taller 3: Árboles AVL (PAA)"]
            UC1(("Insertar y Balancear Nodo"))
            UC2(("Buscar / Modificar / Eliminar"))
            UC3(("Activar / Desactivar Nodo"))
            UC4(("Visualizar Recorridos y Rotaciones"))
        end
        subgraph GRAFO ["Parcial 3: Grafos PERA"]
            UC5(("Calcular Ruta Óptima - Dijkstra"))
            UC6(("Gestionar Ciudades y Aristas CRUD"))
            UC7(("Activar / Desactivar Nodos y Rutas"))
            UC8(("Consultar Dashboard Estadístico y Mapa"))
        end
        UC9(("Cargar / Guardar Persistencia JSON"))
    end

    Usuario --> UC1
    Usuario --> UC2
    Usuario --> UC3
    Usuario --> UC4
    Usuario --> UC5
    Usuario --> UC6
    Usuario --> UC7
    Usuario --> UC8
    UC1 --> UC9
    UC2 --> UC9
    UC6 --> UC9
    UC7 --> UC9
    UC9 --> Sistema
```

### 4.2 Diagramas de Secuencia

#### A. Flujo de Cálculo de Ruta Óptima (Parcial 3 — PERA)

```mermaid
sequenceDiagram
    actor U as Usuario
    participant GUI as MainWindow (gui.py)
    participant G as Graph (graph.py)
    participant VIEW as RoadMapView / GraphCanvas

    U->>GUI: Selecciona Origen, Destino y Criterio
    U->>GUI: Clic en "Calcular ruta"
    GUI->>GUI: Valida Origen != Destino
    alt Criterio == "Combinada"
        GUI->>G: shortest_path_combined(origen, destino)
        G->>G: Normaliza 4 métricas (Min-Max)
    else Criterio individual
        GUI->>G: shortest_path(origen, destino, weight)
    end
    G->>G: Ejecuta Dijkstra con heapq (filtra active == True)
    alt Ruta encontrada
        G-->>GUI: Retorna dict {path, totales de las 4 magnitudes}
        GUI->>GUI: Actualiza tarjeta de resultados
        GUI->>VIEW: Resalta ruta en Mapa / Grafo
    else Sin camino disponible
        G-->>GUI: Retorna None
        GUI-->>U: Muestra alerta "Ruta no encontrada"
    end
```

#### B. Flujo de Inserción Animada y Persistencia (Taller 3 — PAA)

```mermaid
sequenceDiagram
    actor U as Usuario
    participant GUI as MainWindow (gui.py)
    participant AVL as AVLTree (avl.py)
    participant CANVAS as TreeCanvas (60 FPS)
    participant PERS as persistence.py

    U->>GUI: Ingresa clave entera y presiona "Insertar"
    GUI->>AVL: insert_with_trace(valor)
    AVL->>AVL: Recorre BST, inserta hoja y verifica FB
    opt |FB| > 1
        AVL->>AVL: Ejecuta rotación (LL, RR, LR o RL)
    end
    AVL-->>GUI: Retorna lista de pasos (steps)
    GUI->>PERS: save_tree(tree, "data.json")
    PERS->>PERS: Crea respaldo data.json.bak y escribe JSON
    GUI->>CANVAS: Inicia animación de pasos (QTimer)
    CANVAS-->>U: Renderiza comparaciones, inserción y rotaciones
```

### 4.3 Diagramas de Estados

#### A. Ciclo de Estados de un Nodo AVL (Taller 3)

```mermaid
stateDiagram-v2
    [*] --> Inexistente
    Inexistente --> Activo : "insert(clave)"
    Activo --> Inactivo : "deactivate(clave)"
    Inactivo --> Activo : "activate(clave)"
    Activo --> Activo : "modify / rebalance (LL, RR, LR, RL)"
    Activo --> Inexistente : "delete(clave) física"
    Inactivo --> Inexistente : "delete(clave) física"
```

#### B. Ciclo de Estados de una Ciudad / Ruta en PERA (Parcial 3)

```mermaid
stateDiagram-v2
    [*] --> Cargada_Activa : "load_from_json() / add_city()"
    Cargada_Activa --> Desactivada : "deactivate_city() / set_edge_active(False)"
    Desactivada --> Cargada_Activa : "activate_city() / set_edge_active(True)"
    Cargada_Activa --> Evaluada_En_Ruta : "Dijkstra incluye el nodo/arista"
    Evaluada_En_Ruta --> Cargada_Activa : "Nuevo cálculo de ruta"
    Desactivada --> Ignorada_En_Dijkstra : "Omitida en cálculo de caminos"
    Ignorada_En_Dijkstra --> Desactivada : "Mantiene topología intacta"
    Cargada_Activa --> [*] : "remove_city() / remove_edge()"
    Desactivada --> [*] : "remove_city() / remove_edge()"
```

---

## 5. Guía de Instalación y Ejecución

### 5.1 Requisitos e Instalación en Python
Se requiere **Python 3.10+** y entorno virtual `.venv`:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1

# Para Taller 3 (AVL)
pip install -r Taller3_AVL/python/requirements.txt

# Para Parcial 3 (Grafos PERA)
pip install -r Parcial3_Grafos/python/requirements.txt
```

Ejecución de las aplicaciones en Python:
```powershell
# Taller 3 (PAA - Árboles AVL)
python Taller3_AVL/python/main.py

# Parcial 3 (PERA - Grafos)
python Parcial3_Grafos/python/Parcial_3_XX.py
```

### 5.2 Requisitos y Ejecución en C++ (Taller 3)
Requiere compilador `g++` con soporte para **C++17**. Desde la carpeta `Taller3_AVL/cpp/`:

```powershell
g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp
.\EV_LG.exe
```
*(En Linux/macOS puede usarse `make run`)*.

### 5.3 Persistencia y Modos de Ejecución (Con/Sin Datos)
- **Taller 3 Python (`data.json`):** Al iniciar, un diálogo pregunta si se desea cargar el archivo existente o comenzar con un árbol vacío. Cada cambio guarda respaldo `.bak` automáticamente.
- **Taller 3 C++ (`datos_avl.json`):** Al arrancar solicita `s` o `n` para cargar el JSON versión 1 ubicado en el directorio de trabajo.
- **Parcial 3 Python (`graph_data.json` y `road_geometry.json`):** Carga automáticamente la red de 12 ciudades y 38 aristas; si `graph_data.json` no existe, inicia en modo vacío editable desde **Gestión** (creando `graph_data.json.bak` al guardar).

---

## 6. Referencias y Fuentes

1. **Google Maps:** Consulta de distancias terrestres (km) y tiempos estimados de viaje en hora valle entre las 12 capitales colombianas.
2. **Colombia Peajes ([colombiapeajes.com](https://www.colombiapeajes.com)):** Tarifas vigentes de peajes por corredor vial nacional (2026).
3. **CREG — Comisión de Regulación de Energía y Gas:** Circular 339 de 2026 para precios de referencia de gasolina corriente por ciudad capital.
4. **OpenStreetMap & OSRM ([router.project-osrm.org](https://router.project-osrm.org)):** Coordenadas geográficas de ciudades y geometrías reales de carreteras.
5. **Documentación Oficial de Herramientas:** PyQt6, Matplotlib, Folium y Leaflet.js.
