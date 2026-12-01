#pragma once

#include <map>
#include <string>
#include <vector>

struct Nodo {
    std::string id;
    std::string nombre;
    std::string departamento;
    double latitud = 0.0;
    double longitud = 0.0;
    double precio_gasolina = 0.0;
    bool activo = true;
};

struct Arista {
    std::string origen;
    std::string destino;
    double distancia_km = 0.0;
    double tiempo_horas = 0.0;
    double peaje_cop = 0.0;
    double costo_combustible_cop = 0.0;
    bool activa = true;
    std::string categoria = "Primaria";
    bool validada = true;
    std::string fuente = "Google Maps";
    std::string investigador = "Grupo UPC";
};

enum class Criterio { DISTANCIA, TIEMPO, PEAJE, COMBUSTIBLE, COSTO_TOTAL };

struct ResultadoRuta {
    bool encontrado = false;
    std::vector<std::string> camino;
    double distancia_total = 0.0;
    double tiempo_total = 0.0;
    double peaje_total = 0.0;
    double combustible_total = 0.0;
    double costo_total = 0.0;
};

std::string formatearDouble(double valor);
std::string formatearMiles(double valor, int decimales = 2);
std::string nombreCriterio(Criterio criterio);

class Grafo {
public:
    bool agregarNodo(const Nodo& nodo);
    bool eliminarNodo(const std::string& id);
    bool activarDesactivarNodo(const std::string& id, bool activo);
    bool modificarNodo(const std::string& id, const Nodo& nuevosDatos);
    void listarNodos() const;

    bool agregarArista(const Arista& datos);
    bool eliminarArista(const std::string& origen, const std::string& destino, bool bidireccional);
    bool activarDesactivarArista(const std::string& origen, const std::string& destino, bool activa);
    bool modificarArista(const std::string& origen, const std::string& destino, const Arista& nuevosDatos);
    void listarAristas() const;

    ResultadoRuta dijkstra(const std::string& origen, const std::string& destino, Criterio criterio) const;
    void mostrarEstadisticas() const;
    bool cargarDesdeJSON(const std::string& ruta);
    bool guardarEnJSON(const std::string& ruta) const;
    void iniciarVacio();
    void mostrarResumenCarga() const;

    const std::map<std::string, Nodo>& getNodos() const;
    const std::vector<Arista>& getAristas() const;

private:
    std::map<std::string, Nodo> nodos;
    std::vector<Arista> aristas;
    std::vector<Arista>::iterator buscarArista(const std::string& origen, const std::string& destino);
};
