#include "grafo.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
int totalPruebas = 0;
int pruebasOK = 0;
std::vector<std::string> fallos;

void verificar(const std::string& nombre, bool condicion, const std::string& detalle = "") {
    ++totalPruebas;
    if (condicion) {
        ++pruebasOK;
        std::cout << "[OK] " << nombre << '\n';
    } else {
        const std::string mensaje = nombre + (detalle.empty() ? "" : " — " + detalle);
        fallos.push_back(mensaje);
        std::cout << "[FALLO] " << mensaje << '\n';
    }
}

bool iguales(double a, double b) { return a == b; }

bool grafosIguales(const Grafo& a, const Grafo& b) {
    if (a.getNodos().size() != b.getNodos().size() || a.getAristas().size() != b.getAristas().size()) return false;
    for (const auto& par : a.getNodos()) {
        const auto it = b.getNodos().find(par.first);
        if (it == b.getNodos().end()) return false;
        const Nodo& x = par.second;
        const Nodo& y = it->second;
        if (x.id != y.id || x.nombre != y.nombre || x.departamento != y.departamento ||
            !iguales(x.latitud, y.latitud) || !iguales(x.longitud, y.longitud) ||
            !iguales(x.precio_gasolina, y.precio_gasolina) || x.activo != y.activo) return false;
    }
    for (std::size_t i = 0; i < a.getAristas().size(); ++i) {
        const Arista& x = a.getAristas()[i];
        const Arista& y = b.getAristas()[i];
        if (x.origen != y.origen || x.destino != y.destino ||
            !iguales(x.distancia_km, y.distancia_km) || !iguales(x.tiempo_horas, y.tiempo_horas) ||
            !iguales(x.peaje_cop, y.peaje_cop) ||
            !iguales(x.costo_combustible_cop, y.costo_combustible_cop) ||
            x.activa != y.activa || x.categoria != y.categoria || x.validada != y.validada ||
            x.fuente != y.fuente || x.investigador != y.investigador) return false;
    }
    return true;
}

const Arista* buscar(const Grafo& grafo, const std::string& origen, const std::string& destino) {
    for (const Arista& a : grafo.getAristas()) {
        if (a.origen == origen && a.destino == destino) return &a;
    }
    return nullptr;
}
}

int main() {
    const std::string temporal = "data/_test.json";
    Grafo grafo;
    if (!grafo.cargarDesdeJSON("data/graph_data.json")) {
        std::cout << "[FALLO] No se pudo cargar el archivo base.\n";
        return 1;
    }
    verificar("Carga: 12 nodos y 38 aristas", grafo.getNodos().size() == 12 && grafo.getAristas().size() == 38);

    const bool guardadoInicial = grafo.guardarEnJSON(temporal);
    Grafo recargado;
    const bool recargaInicial = guardadoInicial && recargado.cargarDesdeJSON(temporal);
    verificar("Round-trip JSON conserva todos los campos", recargaInicial && grafosIguales(grafo, recargado));

    Nodo tst{"TST", "Test", "Test", 0.0, 0.0, 16000.0, true};
    verificar("Agregar ciudad TST", grafo.agregarNodo(tst));
    verificar("Rechazar ID de ciudad duplicado", !grafo.agregarNodo(tst));
    Nodo tstModificado = tst;
    tstModificado.nombre = "Test editado";
    verificar("Modificar ciudad TST", grafo.modificarNodo("TST", tstModificado));
    verificar("Los nuevos datos de ciudad se aplicaron",
              grafo.getNodos().at("TST").nombre == "Test editado");
    std::ostringstream listado;
    std::streambuf* salidaAnterior = std::cout.rdbuf(listado.rdbuf());
    grafo.listarNodos();
    std::cout.rdbuf(salidaAnterior);
    verificar("Listar ciudades incluye TST", listado.str().find("TST") != std::string::npos);

    Arista ida;
    ida.origen = "TST";
    ida.destino = "CAL";
    ida.distancia_km = 10.0;
    Arista vuelta = ida;
    vuelta.origen = "CAL";
    vuelta.destino = "TST";
    verificar("Agregar arista de prueba para eliminación", grafo.agregarArista(ida));
    verificar("Agregar arista inversa de prueba", grafo.agregarArista(vuelta));
    verificar("Eliminar arista y su inversa", grafo.eliminarArista("TST", "CAL", true));
    verificar("Eliminar bidireccional quitó ambas aristas",
              buscar(grafo, "TST", "CAL") == nullptr && buscar(grafo, "CAL", "TST") == nullptr);

    Arista tstBog;
    tstBog.origen = "TST";
    tstBog.destino = "BOG";
    tstBog.distancia_km = 100.0;
    tstBog.tiempo_horas = 2.0;
    tstBog.peaje_cop = 5000.0;
    verificar("Agregar arista TST->BOG", grafo.agregarArista(tstBog));
    const Arista* agregada = buscar(grafo, "TST", "BOG");
    verificar("Costo combustible agregado = 45714.29",
              agregada != nullptr && agregada->costo_combustible_cop == 45714.29,
              agregada == nullptr ? "arista no encontrada" : "valor=" + std::to_string(agregada->costo_combustible_cop));
    Arista zzz = tstBog;
    zzz.origen = "ZZZ";
    verificar("Rechazar arista con origen inexistente", !grafo.agregarArista(zzz));
    Arista bucle = tstBog;
    bucle.destino = "TST";
    verificar("Rechazar arista autorreferente", !grafo.agregarArista(bucle));
    verificar("Rechazar arista duplicada", !grafo.agregarArista(tstBog));

    Arista modificada = *agregada;
    modificada.distancia_km = 200.0;
    verificar("Modificar arista TST->BOG", grafo.modificarArista("TST", "BOG", modificada));
    const Arista* trasModificar = buscar(grafo, "TST", "BOG");
    verificar("Modificar distancia recalcula combustible = 91428.57",
              trasModificar != nullptr && trasModificar->costo_combustible_cop == 91428.57,
              trasModificar == nullptr ? "arista no encontrada" : "valor=" + std::to_string(trasModificar->costo_combustible_cop));

    verificar("Desactivar arista TST->BOG", grafo.activarDesactivarArista("TST", "BOG", false));
    const Arista* desactivada = buscar(grafo, "TST", "BOG");
    verificar("Arista queda inactiva", desactivada != nullptr && !desactivada->activa);
    verificar("Reactivar arista TST->BOG", grafo.activarDesactivarArista("TST", "BOG", true));
    verificar("Desactivar nodo TST", grafo.activarDesactivarNodo("TST", false));
    verificar("Nodo TST queda inactivo", !grafo.getNodos().at("TST").activo);
    verificar("Reactivar nodo TST", grafo.activarDesactivarNodo("TST", true));

    verificar("Bloquear eliminación de TST con arista activa", !grafo.eliminarNodo("TST"));
    verificar("Desactivar arista antes de eliminar nodo", grafo.activarDesactivarArista("TST", "BOG", false));
    verificar("Eliminar TST cuando solo tiene aristas inactivas", grafo.eliminarNodo("TST"));
    verificar("Nodo TST fue eliminado", grafo.getNodos().find("TST") == grafo.getNodos().end());
    verificar("Arista inactiva asociada también fue eliminada", buscar(grafo, "TST", "BOG") == nullptr);

    const bool guardadoCrud = grafo.guardarEnJSON(temporal);
    Grafo recargadoCrud;
    const bool recargaCrud = guardadoCrud && recargadoCrud.cargarDesdeJSON(temporal);
    verificar("Persistencia CRUD: grafo recargado conserva los cambios",
              recargaCrud && grafosIguales(grafo, recargadoCrud));
    verificar("Persistencia CRUD: TST y su arista siguen eliminados",
              recargaCrud && recargadoCrud.getNodos().find("TST") == recargadoCrud.getNodos().end() &&
              buscar(recargadoCrud, "TST", "BOG") == nullptr);

    verificar("Desactivar MDE", grafo.activarDesactivarNodo("MDE", false));
    verificar("Dijkstra rechaza destino inactivo",
              !grafo.dijkstra("BOG", "MDE", Criterio::DISTANCIA).encontrado);
    verificar("Reactivar MDE", grafo.activarDesactivarNodo("MDE", true));

    std::vector<std::pair<std::string, std::string>> directas;
    for (const Arista& a : grafo.getAristas()) {
        if (a.origen == "BOG" && a.destino == "MDE" && a.activa) directas.emplace_back(a.origen, a.destino);
    }
    for (const auto& par : directas) grafo.activarDesactivarArista(par.first, par.second, false);
    const ResultadoRuta alternativa = grafo.dijkstra("BOG", "MDE", Criterio::DISTANCIA);
    // El archivo actual contiene un camino alternativo BOG->CAL->PEI->MDE.
    verificar("Dijkstra evita la arista directa y busca alternativa",
              alternativa.encontrado && alternativa.camino.size() > 2,
              "el grafo de datos sí tiene una ruta indirecta activa");
    for (const auto& par : directas) grafo.activarDesactivarArista(par.first, par.second, true);

    const ResultadoRuta mismo = grafo.dijkstra("BOG", "BOG", Criterio::DISTANCIA);
    verificar("Dijkstra origen igual a destino devuelve camino unitario y ceros",
              mismo.encontrado && mismo.camino.size() == 1 && mismo.camino.front() == "BOG" &&
              mismo.distancia_total == 0.0 && mismo.tiempo_total == 0.0 && mismo.peaje_total == 0.0 &&
              mismo.combustible_total == 0.0 && mismo.costo_total == 0.0);
    verificar("Dijkstra rechaza ciudad inexistente",
              !grafo.dijkstra("ZZZ", "BOG", Criterio::DISTANCIA).encontrado);

    Nodo aislado{"ISO", "Aislada", "Test", 0.0, 0.0, 16000.0, true};
    grafo.agregarNodo(aislado);
    verificar("Dijkstra devuelve sin ruta para nodo aislado",
              !grafo.dijkstra("BOG", "ISO", Criterio::DISTANCIA).encontrado);

    std::remove(temporal.c_str());
    verificar("Archivo temporal eliminado", std::ifstream(temporal).good() == false);

    std::cout << "\n" << pruebasOK << "/" << totalPruebas << " tests OK\n";
    if (!fallos.empty()) {
        std::cout << "Fallos detallados:\n";
        for (const std::string& fallo : fallos) std::cout << " - " << fallo << '\n';
    }
    return pruebasOK == totalPruebas ? 0 : 1;
}
