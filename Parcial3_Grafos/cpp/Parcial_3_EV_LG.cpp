#include "grafo.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

std::string leerCampo(const std::string& prompt, const std::string& actual = "") {
    std::cout << prompt;
    if (!actual.empty()) std::cout << " [" << actual << "]";
    std::cout << ": ";
    std::string valor;
    std::getline(std::cin, valor);
    return valor.empty() ? actual : valor;
}

double leerDouble(const std::string& prompt, double actual = 0.0, bool permitirVacio = false) {
    while (true) {
        const std::string texto = leerCampo(prompt, permitirVacio ? formatearDouble(actual) : "");
        try {
            std::size_t consumidos = 0;
            const double valor = std::stod(texto, &consumidos);
            if (consumidos == texto.size() && std::isfinite(valor)) return valor;
        } catch (const std::exception&) {
            // Se vuelve a solicitar el valor si no es un número válido.
        }
        std::cout << "ERROR: ingrese un número válido.\n";
    }
}

bool leerBool(const std::string& prompt, bool actual = true, bool permitirVacio = false) {
    while (true) {
        const std::string valor = leerCampo(prompt, permitirVacio ? (actual ? "s" : "n") : "");
        if (valor == "s" || valor == "S" || valor == "si" || valor == "SI") return true;
        if (valor == "n" || valor == "N" || valor == "no" || valor == "NO") return false;
        std::cout << "ERROR: responda s o n.\n";
    }
}
bool diagnosticarRoundTrip() {
    const std::string temporal = "data/_roundtrip_test.json";
    Grafo grafoA;
    Grafo grafoB;
    bool correcto = false;
    std::string campoFallido;

    if (!grafoA.cargarDesdeJSON("data/graph_data.json")) {
        campoFallido = "carga de data/graph_data.json";
    } else if (!grafoA.guardarEnJSON(temporal)) {
        campoFallido = "guardado temporal";
    } else if (!grafoB.cargarDesdeJSON(temporal)) {
        campoFallido = "recarga del archivo temporal";
    } else if (grafoA.getNodos().size() != grafoB.getNodos().size()) {
        campoFallido = "cantidad de nodos";
    } else if (grafoA.getAristas().size() != grafoB.getAristas().size()) {
        campoFallido = "cantidad de aristas";
    } else {
        std::ifstream archivoTemporal(temporal);
        std::string linea;
        bool enCiudades = false;
        bool enAristas = false;
        int ciudadesMostradas = 0;
        int aristasMostradas = 0;
        std::cout << "Fragmento JSON generado (primeras 3 ciudades y 2 aristas):\n";
        while (std::getline(archivoTemporal, linea)) {
            if (linea.find("\"cities\"") != std::string::npos) {
                enCiudades = true;
                continue;
            }
            if (linea.find("\"edges\"") != std::string::npos) {
                enCiudades = false;
                enAristas = true;
                continue;
            }
            if (enCiudades && linea.find("{\"id\"") != std::string::npos && ciudadesMostradas < 3) {
                std::cout << linea << '\n';
                ++ciudadesMostradas;
            } else if (enAristas && linea.find("{\"from\"") != std::string::npos && aristasMostradas < 2) {
                std::cout << linea << '\n';
                ++aristasMostradas;
            }
        }
        for (const auto& par : grafoA.getNodos()) {
            const auto otro = grafoB.getNodos().find(par.first);
            if (otro == grafoB.getNodos().end()) { campoFallido = "nodo.id"; break; }
            const Nodo& a = par.second;
            const Nodo& b = otro->second;
            if (a.nombre != b.nombre) campoFallido = "nodo.nombre";
            else if (a.departamento != b.departamento) campoFallido = "nodo.departamento";
            else if (a.latitud != b.latitud) campoFallido = "nodo.latitud: A=" + formatearDouble(a.latitud) + " B=" + formatearDouble(b.latitud);
            else if (a.longitud != b.longitud) campoFallido = "nodo.longitud: A=" + formatearDouble(a.longitud) + " B=" + formatearDouble(b.longitud);
            else if (a.precio_gasolina != b.precio_gasolina) campoFallido = "nodo.precio_gasolina: A=" + formatearDouble(a.precio_gasolina) + " B=" + formatearDouble(b.precio_gasolina);
            else if (a.activo != b.activo) campoFallido = "nodo.activo";
            if (!campoFallido.empty()) break;
        }
        if (campoFallido.empty()) {
            for (std::size_t i = 0; i < grafoA.getAristas().size(); ++i) {
                const Arista& a = grafoA.getAristas()[i];
                const Arista& b = grafoB.getAristas()[i];
                if (a.origen != b.origen) campoFallido = "arista.origen";
                else if (a.destino != b.destino) campoFallido = "arista.destino";
                else if (a.distancia_km != b.distancia_km) campoFallido = "arista.distancia_km: A=" + formatearDouble(a.distancia_km) + " B=" + formatearDouble(b.distancia_km);
                else if (a.tiempo_horas != b.tiempo_horas) campoFallido = "arista.tiempo_horas: A=" + formatearDouble(a.tiempo_horas) + " B=" + formatearDouble(b.tiempo_horas);
                else if (a.peaje_cop != b.peaje_cop) campoFallido = "arista.peaje_cop: A=" + formatearDouble(a.peaje_cop) + " B=" + formatearDouble(b.peaje_cop);
                else if (a.costo_combustible_cop != b.costo_combustible_cop) campoFallido = "arista.costo_combustible_cop: A=" + formatearDouble(a.costo_combustible_cop) + " B=" + formatearDouble(b.costo_combustible_cop);
                else if (a.activa != b.activa) campoFallido = "arista.activa";
                else if (a.categoria != b.categoria) campoFallido = "arista.categoria";
                else if (a.validada != b.validada) campoFallido = "arista.validada";
                else if (a.fuente != b.fuente) campoFallido = "arista.fuente";
                else if (a.investigador != b.investigador) campoFallido = "arista.investigador";
                if (!campoFallido.empty()) break;
            }
        }
        correcto = campoFallido.empty();
    }

    std::remove(temporal.c_str());
    if (correcto) std::cout << "ROUND-TRIP: OK\n";
    else std::cout << "ROUND-TRIP: FALLÓ en " << campoFallido << '\n';
    return correcto;
}

void gestionarRutas(Grafo& grafo) {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string opcion;
    do {
        std::cout << "\n=== Gestión de Rutas y Ciudades ===\n"
                  << "3.1 Ingresar arista\n"
                  << "3.2 Eliminar arista\n"
                  << "3.3 Activar/Desactivar arista\n"
                  << "3.4 Modificar arista\n"
                  << "3.5 Ingresar ciudad\n"
                  << "3.6 Eliminar ciudad\n"
                  << "3.7 Activar/Desactivar ciudad\n"
                  << "3.8 Modificar ciudad\n"
                  << "3.9 Listar ciudades\n"
                  << "3.10 Listar aristas\n"
                  << "3.0 Volver al menú principal\n"
                  << "Seleccione una opción: ";
        std::getline(std::cin, opcion);

        if (opcion == "3.0" || opcion == "0") continue;
        if (opcion == "3.1") {
            Arista arista;
            arista.origen = leerCampo("ID de ciudad origen");
            arista.destino = leerCampo("ID de ciudad destino");
            arista.distancia_km = leerDouble("Distancia en km");
            arista.tiempo_horas = leerDouble("Tiempo en horas");
            arista.peaje_cop = leerDouble("Costo de peaje en COP");
            arista.activa = leerBool("¿Arista activa? (s/n)");
            if (grafo.agregarArista(arista)) std::cout << "OK: arista ingresada.\n";
            else std::cout << "ERROR: nodos inexistentes, origen igual a destino o arista duplicada.\n";
        } else if (opcion == "3.2") {
            const std::string origen = leerCampo("ID de ciudad origen");
            const std::string destino = leerCampo("ID de ciudad destino");
            std::cout << "¿Eliminar la arista " << origen << "->" << destino << "? (s/n): ";
            std::string confirmar;
            std::getline(std::cin, confirmar);
            if (confirmar != "s" && confirmar != "S") {
                std::cout << "ERROR: operación cancelada.\n";
                continue;
            }
            const bool bidireccional = leerBool("¿Eliminar también la inversa? (s/n)");
            if (grafo.eliminarArista(origen, destino, bidireccional)) std::cout << "OK: arista eliminada.\n";
            else std::cout << "ERROR: no existe la arista indicada.\n";
        } else if (opcion == "3.3") {
            const std::string origen = leerCampo("ID de ciudad origen");
            const std::string destino = leerCampo("ID de ciudad destino");
            const bool activa = leerBool("¿Dejar la arista activa? (s/n)");
            if (grafo.activarDesactivarArista(origen, destino, activa))
                std::cout << "OK: estado de la arista actualizado.\n";
            else std::cout << "ERROR: no existe la arista indicada.\n";
        } else if (opcion == "3.4") {
            const std::string origen = leerCampo("ID de ciudad origen");
            const std::string destino = leerCampo("ID de ciudad destino");
            const auto it = std::find_if(grafo.getAristas().begin(), grafo.getAristas().end(),
                [&origen, &destino](const Arista& a) { return a.origen == origen && a.destino == destino; });
            if (it == grafo.getAristas().end()) {
                std::cout << "ERROR: no existe la arista indicada.\n";
                continue;
            }
            std::cout << "Valores actuales: distancia=" << formatearDouble(it->distancia_km)
                      << " km, tiempo=" << formatearDouble(it->tiempo_horas)
                      << " h, peaje=" << formatearDouble(it->peaje_cop)
                      << " COP, combustible=" << formatearDouble(it->costo_combustible_cop)
                      << " COP, activa=" << (it->activa ? "sí" : "no") << '\n';
            Arista nueva = *it;
            nueva.distancia_km = leerDouble("Nueva distancia en km", nueva.distancia_km, true);
            nueva.tiempo_horas = leerDouble("Nuevo tiempo en horas", nueva.tiempo_horas, true);
            nueva.peaje_cop = leerDouble("Nuevo costo de peaje en COP", nueva.peaje_cop, true);
            nueva.activa = leerBool("¿Arista activa? (s/n, Enter conserva)", nueva.activa, true);
            nueva.categoria = leerCampo("Categoría", nueva.categoria);
            nueva.validada = leerBool("¿Arista validada? (s/n, Enter conserva)", nueva.validada, true);
            nueva.fuente = leerCampo("Fuente", nueva.fuente);
            nueva.investigador = leerCampo("Investigador", nueva.investigador);
            if (grafo.modificarArista(origen, destino, nueva)) std::cout << "OK: arista modificada.\n";
            else std::cout << "ERROR: no se pudo modificar la arista.\n";
        } else if (opcion == "3.5") {
            Nodo nodo;
            nodo.id = leerCampo("ID de ciudad");
            nodo.nombre = leerCampo("Nombre de ciudad");
            nodo.departamento = leerCampo("Departamento");
            nodo.latitud = leerDouble("Latitud");
            nodo.longitud = leerDouble("Longitud");
            nodo.precio_gasolina = leerDouble("Precio de gasolina por galón en COP");
            nodo.activo = leerBool("¿Ciudad activa? (s/n)");
            if (grafo.agregarNodo(nodo)) std::cout << "OK: ciudad ingresada.\n";
            else std::cout << "ERROR: el ID está vacío o ya existe.\n";
        } else if (opcion == "3.6") {
            const std::string id = leerCampo("ID de ciudad a eliminar");
            std::cout << "¿Eliminar la ciudad " << id << "? (s/n): ";
            std::string confirmar;
            std::getline(std::cin, confirmar);
            if (confirmar != "s" && confirmar != "S") {
                std::cout << "ERROR: operación cancelada.\n";
                continue;
            }
            if (grafo.eliminarNodo(id)) std::cout << "OK: ciudad y aristas inactivas asociadas eliminadas.\n";
            else std::cout << "ERROR: ciudad inexistente o tiene aristas activas asociadas.\n";
        } else if (opcion == "3.7") {
            const std::string id = leerCampo("ID de ciudad");
            const bool activa = leerBool("¿Dejar la ciudad activa? (s/n)");
            if (grafo.activarDesactivarNodo(id, activa)) std::cout << "OK: estado de la ciudad actualizado.\n";
            else std::cout << "ERROR: no existe la ciudad indicada.\n";
        } else if (opcion == "3.8") {
            const std::string id = leerCampo("ID de ciudad a modificar");
            const auto it = grafo.getNodos().find(id);
            if (it == grafo.getNodos().end()) {
                std::cout << "ERROR: no existe la ciudad indicada.\n";
                continue;
            }
            const Nodo& actual = it->second;
            std::cout << "Valores actuales: nombre=" << actual.nombre << ", departamento="
                      << actual.departamento << ", latitud=" << formatearDouble(actual.latitud)
                      << ", longitud=" << formatearDouble(actual.longitud) << ", gasolina="
                      << formatearDouble(actual.precio_gasolina) << " COP, activa="
                      << (actual.activo ? "sí" : "no") << '\n';
            Nodo nuevo = actual;
            nuevo.nombre = leerCampo("Nuevo nombre", nuevo.nombre);
            nuevo.departamento = leerCampo("Nuevo departamento", nuevo.departamento);
            nuevo.latitud = leerDouble("Nueva latitud", nuevo.latitud, true);
            nuevo.longitud = leerDouble("Nueva longitud", nuevo.longitud, true);
            nuevo.precio_gasolina = leerDouble("Nuevo precio de gasolina por galón en COP",
                                               nuevo.precio_gasolina, true);
            nuevo.activo = leerBool("¿Ciudad activa? (s/n, Enter conserva)", nuevo.activo, true);
            if (grafo.modificarNodo(id, nuevo)) std::cout << "OK: ciudad modificada.\n";
            else std::cout << "ERROR: no se pudo modificar la ciudad.\n";
        } else if (opcion == "3.9") {
            grafo.listarNodos();
            std::cout << "OK: ciudades listadas.\n";
        } else if (opcion == "3.10") {
            grafo.listarAristas();
            std::cout << "OK: aristas listadas.\n";
        } else {
            std::cout << "ERROR: opción no válida.\n";
        }
    } while (opcion != "3.0" && opcion != "0");
}

void calcularRutaOptima(const Grafo& grafo) {
    std::string origen;
    std::string destino;
    std::cout << "=== Cálculo de Ruta Óptima ===\n"
              << "Ingrese ID de ciudad origen (ej: BOG): ";
    std::cin >> origen;
    std::cout << "Ingrese ID de ciudad destino (ej: MDE): ";
    std::cin >> destino;
    std::cout << "Seleccione criterio de optimización:\n"
              << "  1) Menor distancia\n"
              << "  2) Menor tiempo\n"
              << "  3) Menor costo en peajes\n"
              << "  4) Menor costo en combustible\n"
              << "  5) Menor costo total (peajes + combustible)\n"
              << "Opción: ";
    int opcion = 0;
    if (!(std::cin >> opcion) || opcion < 1 || opcion > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "ERROR: criterio no válido.\n";
        return;
    }
    const Criterio criterio = static_cast<Criterio>(opcion - 1);
    const ResultadoRuta resultado = grafo.dijkstra(origen, destino, criterio);
    if (!resultado.encontrado) {
        std::cout << "No existe una ruta activa entre " << origen << " y " << destino << ".\n";
        return;
    }
    std::cout << "--- Ruta óptima (criterio: " << nombreCriterio(criterio) << ") ---\n";
    for (std::size_t i = 0; i < resultado.camino.size(); ++i) {
        if (i != 0) std::cout << " -> ";
        std::cout << resultado.camino[i];
    }
    std::cout << "\nDistancia total:     " << std::fixed << std::setprecision(2)
              << resultado.distancia_total << " km\n"
              << "Tiempo total:        " << resultado.tiempo_total << " h\n"
              << "Peajes totales:      $" << formatearMiles(resultado.peaje_total) << " COP\n"
              << "Combustible total:   $" << formatearMiles(resultado.combustible_total) << " COP\n"
              << "Costo total:         $" << formatearMiles(resultado.costo_total) << " COP\n";
    std::cout.unsetf(std::ios::floatfield);
}

void mostrarMenu() {
    std::cout << "\n=== PERA: Programa Estadístico de Rutas de Automóviles ===\n"
              << "1. Cargar datos desde archivo JSON\n"
              << "2. Ejecutar sin datos (grafo vacío)\n"
              << "3. Gestionar rutas (CRUD: ingresar, eliminar, desactivar, modificar)\n"
              << "4. Calcular ruta óptima entre dos ciudades (Dijkstra)\n"
              << "5. Mostrar estadísticas descriptivas (resumen de datos)\n"
              << "6. Salir\n"
              << "Seleccione una opción: ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Grafo grafo;
    int opcion = 0;
    do {
        mostrarMenu();
        if (!(std::cin >> opcion)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada no válida. Ingrese un número del 1 al 6.\n";
            continue;
        }
        switch (opcion) {
            case 1: {
                bool cargado = grafo.cargarDesdeJSON("data/graph_data.json");
                if (!cargado) {
                    std::cout << "Ingrese la ruta del archivo JSON alternativo: ";
                    std::string ruta;
                    std::cin >> std::ws;
                    std::getline(std::cin, ruta);
                    cargado = grafo.cargarDesdeJSON(ruta);
                }
                if (cargado) grafo.mostrarResumenCarga();
                break;
            }
            case 2:
                grafo.iniciarVacio();
                std::cout << "Grafo vacío inicializado.\n";
                break;
            case 3:
                gestionarRutas(grafo);
                break;
            case 4:
                calcularRutaOptima(grafo);
                break;
            case 5:
                grafo.mostrarEstadisticas();
                break;
            case 99:
                diagnosticarRoundTrip();
                break;
            case 6:
                if (!grafo.getNodos().empty()) {
                    std::cout << "¿Desea guardar los cambios antes de salir? (s/n): ";
                    char respuesta = 'n';
                    std::cin >> respuesta;
                    if (respuesta == 's' || respuesta == 'S') {
                        grafo.guardarEnJSON("data/graph_data.json");
                    }
                }
                std::cout << "Saliendo del programa.\n";
                break;
            default:
                std::cout << "Opción no válida. Ingrese un número del 1 al 6.\n";
                break;
        }
    } while (opcion != 6);
    return 0;
}
