# Especificación técnica

<div align="center">

**Universidad Popular del Cesar**  
Facultad de Ingeniería y Tecnológicas  
Ingeniería de Sistemas  
Estructura de Datos - Taller 3

## Programa de Aprendizaje de Árboles (AVL) - Implementación en C++

**Integrantes:** E.V. y L.G.  
**Docente:** Adith Pérez  
**Fecha:** 1 de diciembre de 2026

</div>

## 1. Introducción

Los árboles AVL son árboles binarios de búsqueda que mantienen su altura equilibrada mediante rotaciones. El programa implementa sus operaciones principales y ofrece una interfaz visual de consola para observar la estructura, los factores de balance, los recorridos y las rotaciones registradas. Su propósito es apoyar el aprendizaje práctico del comportamiento de esta estructura de datos.

## 2. Requerimientos del sistema

### 2.1 Requerimientos funcionales

| Código | Requerimiento |
|---|---|
| RF-01 | Preguntar al inicio si se desean cargar los datos del archivo JSON. |
| RF-02 | Insertar una clave entera con un valor de texto; ante una clave existente, actualizar el valor y reactivar el nodo si estaba inactivo. |
| RF-03 | Buscar una clave y mostrar sus datos cuando el nodo está activo. |
| RF-04 | Eliminar físicamente una clave del árbol y rebalancear los nodos afectados. |
| RF-05 | Desactivar y activar nodos sin eliminarlos de la estructura. |
| RF-06 | Modificar una clave y su valor; rechazar la operación si la clave nueva ya existe. |
| RF-07 | Mostrar el árbol de lado con el factor de balance y las relaciones entre padre e hijo. |
| RF-08 | Mostrar continuamente los recorridos preorden, inorden y postorden, incluyendo el estado activo de cada nodo. |
| RF-09 | Registrar y mostrar las rotaciones AVL recientes, y permitir limpiar el registro. |
| RF-10 | Guardar y cargar los nodos y su estado en `datos_avl.json`. |

### 2.2 Requerimientos no funcionales

| Código | Requerimiento |
|---|---|
| RNF-01 | El programa se compila con C++17 mediante `g++`. |
| RNF-02 | La interfaz se ejecuta en una consola y usa posicionamiento del cursor para actualizar la pantalla. |
| RNF-03 | El código contempla Windows mediante la API de consola y Linux/macOS mediante secuencias ANSI. |
| RNF-04 | La persistencia usa JSON versión 1 y no requiere bibliotecas externas de JSON. |
| RNF-05 | Los valores se almacenan como texto; el guardado escapa los caracteres especiales JSON y la salida de consola se configura en UTF-8 en Windows. |

## 3. Variables de entrada y salida

### Tabla 1. Variables de entrada

| Variable | Tipo de dato | Rango/Validación | Descripción |
|---|---|---|---|
| Opción del menú | `int` | Valores disponibles: `0` a `9`; se rechazan líneas no enteras o con caracteres sobrantes. | Selecciona una operación. `0` finaliza el programa. |
| Clave | `int` | Debe ser un entero representable por el tipo `int` y ocupar una línea válida. | Identificador numérico usado en las operaciones del árbol. |
| Valor | `std::string` | Una línea de texto; puede contener espacios. En modificación, un valor vacío conserva el valor anterior. | Dato asociado a una clave. |
| Nombre del archivo | `std::string` | Ruta fija `datos_avl.json` en el directorio de trabajo actual. No se solicita por el menú. | Archivo utilizado por las operaciones de carga y guardado. |
| Respuesta de carga | `char` | `s`, `S`, `n` o `N`; otras respuestas vuelven a solicitarse. | Indica si se intenta cargar el archivo al iniciar. |

### Tabla 2. Variables de salida

| Variable | Tipo de dato | Rango/Validación | Descripción |
|---|---|---|---|
| Dibujo del árbol | Texto en consola | Una línea por nodo visible en el espacio disponible de la consola. | Presenta clave, factor de balance, estado activo y relación con el padre. |
| Recorridos | Secuencias de claves en consola | Preorden, inorden y postorden; pueden estar vacíos. | Se muestran en el panel lateral. Las claves inactivas se delimitan con corchetes. |
| Mensajes de estado | `std::string` en consola | Texto asociado al resultado de la operación. | Informa inserciones, errores, búsquedas, persistencia y otras acciones. |
| Log de rotaciones | Secuencia de `std::string` | La interfaz muestra hasta las cinco entradas más recientes. | Describe las rotaciones LL, RR, LR y RL registradas por el árbol. |
| Archivo JSON | Archivo de texto UTF-8 compatible con JSON | Objeto con `version: 1` y el arreglo `nodos`. | Persiste las claves, valores y estados activos en preorden. |

## 4. Diseño de la estructura de datos

### 4.1 Clase `ArbolAVL` y estructura `Nodo`

`Nodo` representa cada elemento del árbol. Contiene la clave entera, el valor de tipo `std::string`, el indicador `activo`, la altura almacenada y punteros a los hijos izquierdo y derecho.

`ArbolAVL` administra la raíz y el registro de rotaciones. Implementa inserción, búsqueda, eliminación física, modificación de claves, activación y desactivación, recorridos y operaciones de persistencia. El destructor libera recursivamente los nodos. La copia del árbol está deshabilitada para evitar liberar dos veces la misma memoria.

### 4.2 Factor de balance y rotaciones

El factor de balance de un nodo se calcula como la altura del subárbol izquierdo menos la altura del subárbol derecho:

```text
FB(nodo) = altura(izquierdo) - altura(derecho)
```

Después de una inserción o eliminación, el árbol actualiza las alturas y rebalancea los nodos afectados. Según el factor del nodo y el de su hijo, aplica una rotación LL (simple a la derecha), RR (simple a la izquierda), LR (doble izquierda-derecha) o RL (doble derecha-izquierda). Las rotaciones se registran para mostrarlas en la interfaz.

El borrado lógico se implementa con el atributo `activo`. Desactivar un nodo cambia ese atributo sin quitarlo del árbol; los recorridos lo incluyen y lo identifican como inactivo. La operación de eliminar, en cambio, retira físicamente el nodo.

## 5. Estrategia de solución

El programa está organizado por responsabilidades dentro de un único archivo fuente, `Taller3_AVL/cpp/EV_LG.cpp`:

1. **Capa lógica:** `ArbolAVL` administra los nodos, las operaciones BST, las alturas, los factores de balance y las rotaciones AVL.
2. **Capa de persistencia:** `guardarJSON` y `cargarJSON` serializan y leen manualmente el formato JSON versión 1, incluidos los nodos inactivos.
3. **Capa de presentación:** las funciones de pantalla y posicionamiento del cursor, junto con `dibujarArbol`, `dibujarRecorridos` y `main`, presentan el estado y reciben las opciones del usuario.

La separación es funcional; las capas no están divididas en módulos o archivos independientes. Al insertar o eliminar, la interfaz mantiene visible la estructura y luego resalta cada nueva entrada del log de rotaciones durante un segundo, redibujando la pantalla entre pausas. El árbol mostrado corresponde al estado resultante de la operación; no se guardan instantáneas intermedias de cada rotación.

## 6. Diagramas UML

### 6.1 Diagrama de Casos de Uso

Resume las interacciones del usuario con las operaciones disponibles del programa.  
Identifica las funciones de gestión, consulta y persistencia del árbol.  
Delimita los servicios accesibles desde la interfaz de consola.  
**[INSERTAR IMAGEN: casos_uso.png]**

### 6.2 Diagrama de Clases

Representa la estructura de `ArbolAVL` y `Nodo`, así como sus atributos y operaciones.  
Muestra la relación entre la raíz, los nodos y los subárboles.  
Describe los componentes que sostienen las operaciones AVL.  
**[INSERTAR IMAGEN: clases.png]**

### 6.3 Diagrama de Secuencia

Describe el intercambio de acciones entre el usuario, la interfaz y el árbol para una operación.  
Puede ilustrar el flujo de inserción, búsqueda o persistencia.  
Ordena temporalmente las solicitudes y respuestas del sistema.  
**[INSERTAR IMAGEN: secuencia.png]**

### 6.4 Diagrama de Estados

Presenta los estados relevantes de un nodo durante su ciclo de uso.  
Ilustra los cambios entre activo e inactivo y las operaciones asociadas.  
Resume las transiciones que conserva el atributo `activo`.  
**[INSERTAR IMAGEN: estados.png]**

## 7. Manual de usuario rápido

### 7.1 Compilar

Desde `Taller3_AVL/cpp/`, compila en Windows con:

```powershell
g++ -std=c++17 -Wall -Wextra -o EV_LG.exe EV_LG.cpp
```

En Linux o macOS:

```bash
g++ -std=c++17 -Wall -Wextra -o EV_LG EV_LG.cpp
```

### 7.2 Ejecutar

En Windows PowerShell:

```powershell
.\EV_LG.exe
```

En Linux o macOS:

```bash
./EV_LG
```

Al iniciar, responde `s` para intentar cargar `datos_avl.json` o `n` para comenzar sin cargar datos. Ejecuta el programa desde `Taller3_AVL/cpp/` para usar el archivo JSON de esa carpeta.

### 7.3 Opciones del menú

| Opción | Acción |
|---|---|
| 1 | Insertar una clave y un valor. |
| 2 | Eliminar físicamente una clave. |
| 3 | Desactivar una clave sin eliminar el nodo. |
| 4 | Activar un nodo inactivo. |
| 5 | Buscar una clave activa. |
| 6 | Modificar una clave y su valor. Un valor nuevo vacío conserva el anterior. |
| 7 | Guardar el árbol en `datos_avl.json`. |
| 8 | Cargar el árbol desde `datos_avl.json`. |
| 9 | Limpiar el registro de rotaciones. |
| 0 | Salir del programa. |

Después de una operación, presiona Enter cuando aparezca el mensaje de continuación. Las opciones 7 y 8 trabajan con el archivo `datos_avl.json` del directorio de trabajo actual.
