#include "grafo.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <sstream>
#include <stdexcept>

namespace {
// Representación sencilla de los tipos JSON necesarios para este archivo.
struct ValorJSON {
    enum class Tipo { Nulo, Booleano, Numero, Cadena, Arreglo, Objeto } tipo = Tipo::Nulo;
    bool booleano = false;
    double numero = 0.0;
    std::string cadena;
    std::vector<ValorJSON> arreglo;
    std::map<std::string, ValorJSON> objeto;
};

class ParserJSON {
public:
    explicit ParserJSON(const std::string& texto) : texto_(texto) {}

    ValorJSON analizar() {
        ValorJSON resultado = leerValor();
        omitirEspacios();
        if (posicion_ != texto_.size()) {
            throw std::runtime_error("Hay contenido adicional después del JSON.");
        }
        return resultado;
    }

private:
    const std::string& texto_;
    std::size_t posicion_ = 0;

    void omitirEspacios() {
        while (posicion_ < texto_.size() &&
               std::isspace(static_cast<unsigned char>(texto_[posicion_]))) {
            ++posicion_;
        }
    }

    char siguiente() const {
        return posicion_ < texto_.size() ? texto_[posicion_] : '\0';
    }

    void esperar(char esperado) {
        omitirEspacios();
        if (siguiente() != esperado) {
            throw std::runtime_error(std::string("Se esperaba '") + esperado + "'.");
        }
        ++posicion_;
    }

    std::string leerCadena() {
        esperar('"');
        std::string resultado;
        while (posicion_ < texto_.size()) {
            const char caracter = texto_[posicion_++];
            if (caracter == '"') return resultado;
            if (caracter != '\\') {
                resultado += caracter;
                continue;
            }
            if (posicion_ >= texto_.size()) {
                throw std::runtime_error("Escape incompleto en una cadena.");
            }
            const char escape = texto_[posicion_++];
            switch (escape) {
                case '"': resultado += '"'; break;
                case '\\': resultado += '\\'; break;
                case '/': resultado += '/'; break;
                case 'n': resultado += '\n'; break;
                case 't': resultado += '\t'; break;
                case 'r': resultado += '\r'; break;
                case 'b': resultado += '\b'; break;
                case 'f': resultado += '\f'; break;
                default: throw std::runtime_error("Escape de cadena no soportado.");
            }
        }
        throw std::runtime_error("Cadena sin comilla de cierre.");
    }

    ValorJSON leerNumero() {
        const std::size_t inicio = posicion_;
        if (siguiente() == '-') ++posicion_;
        while (std::isdigit(static_cast<unsigned char>(siguiente()))) ++posicion_;
        if (siguiente() == '.') {
            ++posicion_;
            while (std::isdigit(static_cast<unsigned char>(siguiente()))) ++posicion_;
        }
        if (siguiente() == 'e' || siguiente() == 'E') {
            ++posicion_;
            if (siguiente() == '+' || siguiente() == '-') ++posicion_;
            while (std::isdigit(static_cast<unsigned char>(siguiente()))) ++posicion_;
        }
        if (inicio == posicion_) throw std::runtime_error("Número JSON inválido.");
        const std::string token = texto_.substr(inicio, posicion_ - inicio);
        std::istringstream flujo(token);
        ValorJSON valor;
        valor.tipo = ValorJSON::Tipo::Numero;
        flujo >> valor.numero;
        if (!flujo || !std::isfinite(valor.numero)) {
            throw std::runtime_error("Número JSON fuera de rango o inválido.");
        }
        return valor;
    }

    ValorJSON leerValor() {
        omitirEspacios();
        const char caracter = siguiente();
        if (caracter == '{') {
            ++posicion_;
            ValorJSON valor;
            valor.tipo = ValorJSON::Tipo::Objeto;
            omitirEspacios();
            if (siguiente() == '}') { ++posicion_; return valor; }
            while (true) {
                omitirEspacios();
                if (siguiente() != '"') throw std::runtime_error("Clave de objeto inválida.");
                std::string clave = leerCadena();
                esperar(':');
                if (!valor.objeto.emplace(clave, leerValor()).second) {
                    throw std::runtime_error("Clave duplicada en objeto JSON: " + clave);
                }
                omitirEspacios();
                if (siguiente() == '}') { ++posicion_; break; }
                esperar(',');
            }
            return valor;
        }
        if (caracter == '[') {
            ++posicion_;
            ValorJSON valor;
            valor.tipo = ValorJSON::Tipo::Arreglo;
            omitirEspacios();
            if (siguiente() == ']') { ++posicion_; return valor; }
            while (true) {
                valor.arreglo.push_back(leerValor());
                omitirEspacios();
                if (siguiente() == ']') { ++posicion_; break; }
                esperar(',');
            }
            return valor;
        }
        if (caracter == '"') {
            ValorJSON valor;
            valor.tipo = ValorJSON::Tipo::Cadena;
            valor.cadena = leerCadena();
            return valor;
        }
        if (caracter == '-' || std::isdigit(static_cast<unsigned char>(caracter))) {
            return leerNumero();
        }
        const auto leerLiteral = [this](const std::string& literal) {
            if (texto_.compare(posicion_, literal.size(), literal) != 0) {
                throw std::runtime_error("Valor JSON inválido.");
            }
            posicion_ += literal.size();
        };
        ValorJSON valor;
        if (caracter == 't') {
            leerLiteral("true"); valor.tipo = ValorJSON::Tipo::Booleano; valor.booleano = true;
        } else if (caracter == 'f') {
            leerLiteral("false"); valor.tipo = ValorJSON::Tipo::Booleano; valor.booleano = false;
        } else if (caracter == 'n') {
            leerLiteral("null");
        } else {
            throw std::runtime_error("Valor JSON inesperado.");
        }
        return valor;
    }
};

const ValorJSON& campoObligatorio(const ValorJSON& objeto, const std::string& nombre,
                                  ValorJSON::Tipo tipo) {
    if (objeto.tipo != ValorJSON::Tipo::Objeto) {
        throw std::runtime_error("Se esperaba un objeto JSON.");
    }
    const auto encontrado = objeto.objeto.find(nombre);
    if (encontrado == objeto.objeto.end()) {
        throw std::runtime_error("Falta el campo obligatorio '" + nombre + "'.");
    }
    if (encontrado->second.tipo != tipo) {
        throw std::runtime_error("Tipo incorrecto para el campo '" + nombre + "'.");
    }
    return encontrado->second;
}

double numeroOpcional(const ValorJSON& objeto, const std::string& nombre, double defecto) {
    const auto encontrado = objeto.objeto.find(nombre);
    if (encontrado == objeto.objeto.end()) return defecto;
    if (encontrado->second.tipo != ValorJSON::Tipo::Numero) {
        throw std::runtime_error("Tipo incorrecto para el campo '" + nombre + "'.");
    }
    return encontrado->second.numero;
}

bool booleanoOpcional(const ValorJSON& objeto, const std::string& nombre, bool defecto) {
    const auto encontrado = objeto.objeto.find(nombre);
    if (encontrado == objeto.objeto.end()) return defecto;
    if (encontrado->second.tipo != ValorJSON::Tipo::Booleano) {
        throw std::runtime_error("Tipo incorrecto para el campo '" + nombre + "'.");
    }
    return encontrado->second.booleano;
}

std::string cadenaOpcional(const ValorJSON& objeto, const std::string& nombre,
                           const std::string& defecto) {
    const auto encontrado = objeto.objeto.find(nombre);
    if (encontrado == objeto.objeto.end()) return defecto;
    if (encontrado->second.tipo != ValorJSON::Tipo::Cadena) {
        throw std::runtime_error("Tipo incorrecto para el campo '" + nombre + "'.");
    }
    return encontrado->second.cadena;
}

std::string escaparJSON(const std::string& texto) {
    std::ostringstream salida;
    for (const unsigned char caracter : texto) {
        switch (caracter) {
            case '"': salida << "\\\""; break;
            case '\\': salida << "\\\\"; break;
            case '\n': salida << "\\n"; break;
            case '\t': salida << "\\t"; break;
            case '\r': salida << "\\r"; break;
            case '\b': salida << "\\b"; break;
            case '\f': salida << "\\f"; break;
            default:
                if (caracter < 0x20) {
                    salida << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                           << static_cast<int>(caracter) << std::dec << std::setfill(' ');
                } else {
                    salida << static_cast<char>(caracter);
                }
        }
    }
    return salida.str();
}
}

std::string formatearDouble(double valor) {
    if (valor == 0.0) return "0";
    for (int precision = 0; precision <= 17; ++precision) {
        std::ostringstream salida;
        salida << std::setprecision(precision) << valor;
        const std::string texto = salida.str();
        if (texto.find_first_of("eE") != std::string::npos) continue;
        try {
            std::size_t consumidos = 0;
            const double reparsed = std::stod(texto, &consumidos);
            if (consumidos == texto.size() && reparsed == valor) return texto;
        } catch (const std::exception&) {
            // Se prueba la siguiente precisión disponible.
        }
    }
    std::ostringstream salida;
    salida << std::fixed << std::setprecision(10) << valor;
    std::string texto = salida.str();
    while (!texto.empty() && texto.back() == '0') texto.pop_back();
    if (!texto.empty() && texto.back() == '.') texto.pop_back();
    return texto.empty() || texto == "-0" ? "0" : texto;
}

std::string formatearMiles(double valor, int decimales) {
    std::ostringstream salida;
    salida << std::fixed << std::setprecision(decimales) << std::fabs(valor);
    std::string texto = salida.str();
    const std::size_t punto = texto.find('.');
    std::string entero = texto.substr(0, punto);
    const std::string fraccion = punto == std::string::npos ? "" : texto.substr(punto);
    for (std::ptrdiff_t i = static_cast<std::ptrdiff_t>(entero.size()) - 3; i > 0; i -= 3) {
        entero.insert(static_cast<std::size_t>(i), ",");
    }
    return (valor < 0.0 ? "-" : "") + entero + fraccion;
}

std::string nombreCriterio(Criterio criterio) {
    switch (criterio) {
        case Criterio::DISTANCIA: return "menor distancia";
        case Criterio::TIEMPO: return "menor tiempo";
        case Criterio::PEAJE: return "menor costo en peajes";
        case Criterio::COMBUSTIBLE: return "menor costo en combustible";
        case Criterio::COSTO_TOTAL: return "menor costo total";
    }
    return "criterio desconocido";
}

bool Grafo::agregarNodo(const Nodo& nodo) {
        if (nodo.id.empty() || nodos.find(nodo.id) != nodos.end()) return false;
        nodos.emplace(nodo.id, nodo);
        return true;
    }

bool Grafo::eliminarNodo(const std::string& id) {
        if (nodos.find(id) == nodos.end()) return false;
        for (const Arista& arista : aristas) {
            if (arista.activa && (arista.origen == id || arista.destino == id)) return false;
        }
        aristas.erase(std::remove_if(aristas.begin(), aristas.end(), [&id](const Arista& arista) {
            return arista.origen == id || arista.destino == id;
        }), aristas.end());
        nodos.erase(id);
        return true;
    }

bool Grafo::activarDesactivarNodo(const std::string& id, bool activo) {
        const auto encontrado = nodos.find(id);
        if (encontrado == nodos.end()) return false;
        encontrado->second.activo = activo;
        return true;
    }

bool Grafo::modificarNodo(const std::string& id, const Nodo& nuevosDatos) {
        const auto encontrado = nodos.find(id);
        if (encontrado == nodos.end() || nuevosDatos.id != id) return false;
        encontrado->second = nuevosDatos;
        return true;
    }

void Grafo::listarNodos() const {
        std::cout << std::left << std::setw(8) << "ID" << std::setw(24) << "Ciudad"
                  << std::setw(24) << "Departamento" << std::right << std::setw(12) << "Latitud"
                  << std::setw(12) << "Longitud" << std::setw(16) << "Gasolina COP"
                  << std::setw(10) << "Estado" << '\n';
        for (const auto& par : nodos) {
            const Nodo& nodo = par.second;
            std::cout << std::left << std::setw(8) << nodo.id << std::setw(24) << nodo.nombre
                      << std::setw(24) << nodo.departamento << std::right << std::setw(12)
                      << formatearDouble(nodo.latitud) << std::setw(12) << formatearDouble(nodo.longitud)
                      << std::setw(16) << formatearDouble(nodo.precio_gasolina)
                      << std::setw(10) << (nodo.activo ? "Activa" : "Inactiva") << '\n';
        }
    }

bool Grafo::agregarArista(const Arista& datos) {
        if (nodos.find(datos.origen) == nodos.end() || nodos.find(datos.destino) == nodos.end() ||
            datos.origen == datos.destino || buscarArista(datos.origen, datos.destino) != aristas.end()) {
            return false;
        }
        Arista arista = datos;
        arista.costo_combustible_cop = std::round((arista.distancia_km / 35.0) *
            nodos.at(arista.origen).precio_gasolina * 100.0) / 100.0;
        aristas.push_back(arista);
        return true;
    }

bool Grafo::eliminarArista(const std::string& origen, const std::string& destino, bool bidireccional) {
        const auto anterior = aristas.size();
        aristas.erase(std::remove_if(aristas.begin(), aristas.end(),
            [&origen, &destino, bidireccional](const Arista& arista) {
                return (arista.origen == origen && arista.destino == destino) ||
                    (bidireccional && arista.origen == destino && arista.destino == origen);
            }), aristas.end());
        return aristas.size() != anterior;
    }

bool Grafo::activarDesactivarArista(const std::string& origen, const std::string& destino, bool activa) {
        auto arista = buscarArista(origen, destino);
        if (arista == aristas.end()) return false;
        arista->activa = activa;
        return true;
    }

bool Grafo::modificarArista(const std::string& origen, const std::string& destino,
                         const Arista& nuevosDatos) {
        auto arista = buscarArista(origen, destino);
        if (arista == aristas.end() || nuevosDatos.origen != origen || nuevosDatos.destino != destino) {
            return false;
        }
        const bool cambioDistancia = arista->distancia_km != nuevosDatos.distancia_km;
        *arista = nuevosDatos;
        if (cambioDistancia) {
            arista->costo_combustible_cop = std::round((arista->distancia_km / 35.0) *
                nodos.at(origen).precio_gasolina * 100.0) / 100.0;
        }
        return true;
    }

void Grafo::listarAristas() const {
        std::cout << std::left << std::setw(10) << "Origen" << std::setw(10) << "Destino"
                  << std::right << std::setw(14) << "Dist. km" << std::setw(14) << "Horas"
                  << std::setw(18) << "Peaje COP" << std::setw(20) << "Combustible COP"
                  << std::setw(12) << "Estado" << '\n';
        for (const Arista& arista : aristas) {
            std::cout << std::left << std::setw(10) << arista.origen << std::setw(10) << arista.destino
                      << std::right << std::setw(14) << formatearDouble(arista.distancia_km)
                      << std::setw(14) << formatearDouble(arista.tiempo_horas)
                      << std::setw(18) << formatearDouble(arista.peaje_cop)
                      << std::setw(20) << formatearDouble(arista.costo_combustible_cop)
                      << std::setw(12) << (arista.activa ? "Activa" : "Inactiva") << '\n';
        }
    }

ResultadoRuta Grafo::dijkstra(const std::string& origen, const std::string& destino,
                           Criterio criterio) const {
        ResultadoRuta resultado;
        const auto nodoOrigen = nodos.find(origen);
        const auto nodoDestino = nodos.find(destino);
        if (nodoOrigen == nodos.end() || nodoDestino == nodos.end() ||
            !nodoOrigen->second.activo || !nodoDestino->second.activo) return resultado;
        if (origen == destino) {
            resultado.encontrado = true;
            resultado.camino.push_back(origen);
            return resultado;
        }

        using EntradaCola = std::pair<double, std::string>;
        std::priority_queue<EntradaCola, std::vector<EntradaCola>, std::greater<EntradaCola>> pendientes;
        std::map<std::string, double> distancias;
        std::map<std::string, std::string> predecesores;
        for (const auto& par : nodos) {
            if (par.second.activo) distancias[par.first] = std::numeric_limits<double>::infinity();
        }
        distancias[origen] = 0.0;
        pendientes.emplace(0.0, origen);

        while (!pendientes.empty()) {
            const auto actual = pendientes.top();
            pendientes.pop();
            const double costoActual = actual.first;
            const std::string& ciudad = actual.second;
            if (costoActual > distancias.at(ciudad)) continue;
            if (ciudad == destino) break;
            for (const Arista& arista : aristas) {
                if (!arista.activa || arista.origen != ciudad) continue;
                const auto vecino = nodos.find(arista.destino);
                if (vecino == nodos.end() || !vecino->second.activo) continue;
                double peso = 0.0;
                switch (criterio) {
                    case Criterio::DISTANCIA: peso = arista.distancia_km; break;
                    case Criterio::TIEMPO: peso = arista.tiempo_horas; break;
                    case Criterio::PEAJE: peso = arista.peaje_cop; break;
                    case Criterio::COMBUSTIBLE: peso = arista.costo_combustible_cop; break;
                    case Criterio::COSTO_TOTAL: peso = arista.peaje_cop + arista.costo_combustible_cop; break;
                }
                const double candidato = costoActual + peso;
                if (candidato < distancias.at(arista.destino)) {
                    distancias[arista.destino] = candidato;
                    predecesores[arista.destino] = ciudad;
                    pendientes.emplace(candidato, arista.destino);
                }
            }
        }
        if (!std::isfinite(distancias.at(destino))) return resultado;

        for (std::string ciudad = destino;; ciudad = predecesores.at(ciudad)) {
            resultado.camino.push_back(ciudad);
            if (ciudad == origen) break;
            if (predecesores.find(ciudad) == predecesores.end()) return ResultadoRuta{};
        }
        std::reverse(resultado.camino.begin(), resultado.camino.end());
        for (std::size_t i = 1; i < resultado.camino.size(); ++i) {
            const auto arista = std::find_if(aristas.begin(), aristas.end(),
                [&resultado, i](const Arista& candidata) {
                    return candidata.activa && candidata.origen == resultado.camino[i - 1] &&
                           candidata.destino == resultado.camino[i];
                });
            if (arista == aristas.end()) return ResultadoRuta{};
            resultado.distancia_total += arista->distancia_km;
            resultado.tiempo_total += arista->tiempo_horas;
            resultado.peaje_total += arista->peaje_cop;
            resultado.combustible_total += arista->costo_combustible_cop;
        }
        resultado.costo_total = resultado.peaje_total + resultado.combustible_total;
        resultado.encontrado = true;
        return resultado;
    }

void Grafo::mostrarEstadisticas() const {
        const std::size_t nodosInactivos = static_cast<std::size_t>(std::count_if(
            nodos.begin(), nodos.end(), [](const auto& par) { return !par.second.activo; }));
        const std::size_t aristasInactivas = static_cast<std::size_t>(std::count_if(
            aristas.begin(), aristas.end(), [](const Arista& a) { return !a.activa; }));
        std::cout << "\n================ RESUMEN DE DATOS ================\n"
                  << "RESUMEN GENERAL\n"
                  << "Total de ciudades: " << nodos.size() << " (activas: "
                  << nodos.size() - nodosInactivos << ", inactivas: " << nodosInactivos << ")\n"
                  << "Total de aristas: " << aristas.size() << " (activas: "
                  << aristas.size() - aristasInactivas << ", inactivas: " << aristasInactivas << ")\n";

        std::vector<double> distancias, tiempos, peajes, combustibles;
        std::vector<const Arista*> activas;
        for (const Arista& arista : aristas) {
            if (!arista.activa) continue;
            activas.push_back(&arista);
            distancias.push_back(arista.distancia_km);
            tiempos.push_back(arista.tiempo_horas);
            peajes.push_back(arista.peaje_cop);
            combustibles.push_back(arista.costo_combustible_cop);
        }
        const auto imprimirMetrica = [](const std::string& nombre, std::vector<double> valores) {
            std::cout << "\n" << nombre << '\n';
            if (valores.empty()) {
                std::cout << "  Sin aristas activas.\n";
                return;
            }
            const double total = std::accumulate(valores.begin(), valores.end(), 0.0);
            const double media = total / static_cast<double>(valores.size());
            std::sort(valores.begin(), valores.end());
            const std::size_t medio = valores.size() / 2;
            const double mediana = valores.size() % 2 == 0
                ? (valores[medio - 1] + valores[medio]) / 2.0 : valores[medio];
            std::cout << "  Mínimo: " << formatearMiles(valores.front())
                      << " | Máximo: " << formatearMiles(valores.back())
                      << " | Media: " << formatearMiles(media)
                      << " | Mediana: " << formatearMiles(mediana)
                      << " | Total: " << formatearMiles(total) << '\n';
        };
        std::cout << "\nMÉTRICAS DE ARISTAS ACTIVAS\n";
        imprimirMetrica("Distancia (km)", distancias);
        imprimirMetrica("Tiempo (h)", tiempos);
        imprimirMetrica("Peajes (COP)", peajes);
        imprimirMetrica("Combustible (COP)", combustibles);

        std::vector<const Arista*> porDistancia = activas;
        std::sort(porDistancia.begin(), porDistancia.end(), [](const Arista* a, const Arista* b) {
            if (a->distancia_km != b->distancia_km) return a->distancia_km > b->distancia_km;
            if (a->origen != b->origen) return a->origen < b->origen;
            return a->destino < b->destino;
        });
        std::vector<const Arista*> porCosto = activas;
        std::sort(porCosto.begin(), porCosto.end(), [](const Arista* a, const Arista* b) {
            const double costoA = a->peaje_cop + a->costo_combustible_cop;
            const double costoB = b->peaje_cop + b->costo_combustible_cop;
            if (costoA != costoB) return costoA > costoB;
            if (a->origen != b->origen) return a->origen < b->origen;
            return a->destino < b->destino;
        });
        const auto imprimirTop = [](const std::string& titulo, const std::vector<const Arista*>& lista) {
            std::cout << "\n" << titulo << '\n' << std::left << std::setw(8) << "#"
                      << std::setw(20) << "Ruta" << std::right << std::setw(18) << "Distancia km"
                      << std::setw(20) << "Costo total COP" << '\n';
            const std::size_t limite = std::min<std::size_t>(5, lista.size());
            for (std::size_t i = 0; i < limite; ++i) {
                const Arista& a = *lista[i];
                const double costo = a.peaje_cop + a.costo_combustible_cop;
                std::cout << std::left << std::setw(8) << (i + 1)
                          << std::setw(20) << (a.origen + "->" + a.destino) << std::right
                          << std::setw(18) << formatearDouble(a.distancia_km)
                          << std::setw(20) << formatearMiles(costo) << '\n';
            }
            if (limite == 0) std::cout << "Sin aristas activas.\n";
        };
        imprimirTop("TOP 5 RUTAS CON MAYOR DISTANCIA", porDistancia);
        imprimirTop("TOP 5 RUTAS CON MAYOR COSTO TOTAL", porCosto);

        std::map<std::string, std::pair<std::size_t, std::size_t>> grados;
        for (const auto& par : nodos) if (par.second.activo) grados[par.first] = {0, 0};
        for (const Arista& arista : aristas) {
            if (!arista.activa) continue;
            if (grados.find(arista.origen) != grados.end()) ++grados[arista.origen].first;
            if (grados.find(arista.destino) != grados.end()) ++grados[arista.destino].second;
        }
        std::vector<std::pair<std::string, std::size_t>> ranking;
        for (const auto& par : grados) ranking.emplace_back(par.first, par.second.first);
        std::sort(ranking.begin(), ranking.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        std::vector<std::string> hubs;
        for (std::size_t i = 0; i < std::min<std::size_t>(3, ranking.size()); ++i) hubs.push_back(ranking[i].first);
        std::cout << "\nGRADO DE CIUDADES (aristas activas)\n" << std::left << std::setw(10) << "Ciudad"
                  << std::setw(22) << "Nombre" << std::right << std::setw(16) << "Grado salida"
                  << std::setw(16) << "Grado entrada" << '\n';
        for (const auto& par : grados) {
            const std::string marca = std::find(hubs.begin(), hubs.end(), par.first) != hubs.end() ? " *" : "";
            std::cout << std::left << std::setw(10) << (par.first + marca)
                      << std::setw(22) << nodos.at(par.first).nombre << std::right
                      << std::setw(16) << par.second.first << std::setw(16) << par.second.second << '\n';
        }
        std::cout << "* Hub de origen (top 3 por grado de salida)\n"
                  << "===================================================\n";
    }

bool Grafo::cargarDesdeJSON(const std::string& ruta) {
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) {
            std::cerr << "No se pudo abrir el archivo JSON: " << ruta << '\n';
            return false;
        }
        try {
            std::ostringstream contenido;
            contenido << archivo.rdbuf();
            if (archivo.bad()) throw std::runtime_error("Error al leer el archivo.");
            const ValorJSON raiz = ParserJSON(contenido.str()).analizar();
            const ValorJSON& ciudades = campoObligatorio(raiz, "cities", ValorJSON::Tipo::Arreglo);
            const ValorJSON& conexiones = campoObligatorio(raiz, "edges", ValorJSON::Tipo::Arreglo);

            std::map<std::string, Nodo> nuevosNodos;
            std::vector<Arista> nuevasAristas;
            for (const ValorJSON& ciudad : ciudades.arreglo) {
                Nodo nodo;
                nodo.id = campoObligatorio(ciudad, "id", ValorJSON::Tipo::Cadena).cadena;
                nodo.nombre = campoObligatorio(ciudad, "name", ValorJSON::Tipo::Cadena).cadena;
                nodo.departamento = cadenaOpcional(ciudad, "department", "N/A");
                nodo.latitud = campoObligatorio(ciudad, "lat", ValorJSON::Tipo::Numero).numero;
                nodo.longitud = campoObligatorio(ciudad, "lon", ValorJSON::Tipo::Numero).numero;
                nodo.precio_gasolina = campoObligatorio(ciudad, "fuel_price_cop", ValorJSON::Tipo::Numero).numero;
                nodo.activo = booleanoOpcional(ciudad, "active", true);
                if (!nuevosNodos.emplace(nodo.id, nodo).second) {
                    throw std::runtime_error("Identificador de ciudad duplicado: " + nodo.id);
                }
            }

            for (const ValorJSON& conexion : conexiones.arreglo) {
                Arista arista;
                arista.origen = campoObligatorio(conexion, "from", ValorJSON::Tipo::Cadena).cadena;
                arista.destino = campoObligatorio(conexion, "to", ValorJSON::Tipo::Cadena).cadena;
                arista.distancia_km = campoObligatorio(conexion, "distance_km", ValorJSON::Tipo::Numero).numero;
                arista.tiempo_horas = campoObligatorio(conexion, "time_hours", ValorJSON::Tipo::Numero).numero;
                arista.peaje_cop = campoObligatorio(conexion, "toll_cost_cop", ValorJSON::Tipo::Numero).numero;
                if (nuevosNodos.find(arista.origen) == nuevosNodos.end() ||
                    nuevosNodos.find(arista.destino) == nuevosNodos.end()) {
                    throw std::runtime_error("Una arista referencia una ciudad inexistente.");
                }
                // Si el JSON no trae costo, se estima con el combustible de la ciudad de origen.
                arista.costo_combustible_cop = numeroOpcional(
                    conexion, "fuel_cost_cop",
                    std::round((arista.distancia_km / 35.0) *
                               nuevosNodos.at(arista.origen).precio_gasolina * 100.0) / 100.0);
                arista.activa = booleanoOpcional(conexion, "active", true);
                arista.categoria = cadenaOpcional(conexion, "category", "Primaria");
                arista.validada = booleanoOpcional(conexion, "validated", true);
                arista.fuente = cadenaOpcional(conexion, "source", "Google Maps");
                arista.investigador = cadenaOpcional(conexion, "researcher", "Grupo UPC");
                nuevasAristas.push_back(arista);
            }
            nodos = std::move(nuevosNodos);
            aristas = std::move(nuevasAristas);
            std::cout << "Datos cargados correctamente desde: " << ruta << '\n';
            return true;
        } catch (const std::exception& error) {
            std::cerr << "JSON inválido o incompatible (" << ruta << "): " << error.what() << '\n';
            return false;
        }
    }

bool Grafo::guardarEnJSON(const std::string& ruta) const {
        std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
        if (!archivo) {
            std::cerr << "No se pudo crear o escribir el archivo JSON: " << ruta << '\n';
            return false;
        }
        const std::time_t ahora = std::time(nullptr);
        const std::tm* tiempoLocal = std::localtime(&ahora);
        archivo << "{\n  \"_meta\": {\n"
                << "    \"description\": \"Rutas terrestres entre ciudades de Colombia - PERA\",\n"
                << "    \"saved_at\": \"";
        if (tiempoLocal != nullptr) archivo << std::put_time(tiempoLocal, "%Y-%m-%dT%H:%M:%S");
        archivo << "\",\n    \"directed\": true,\n"
                << "    \"graphs\": [\"distance\", \"toll\", \"fuel\"],\n"
                << "    \"assumptions\": {\"km_per_gallon\": 35, "
                << "\"fuel_price_source\": \"precio por ciudad\"}\n  },\n  \"cities\": [\n";
        std::size_t indice = 0;
        for (const auto& par : nodos) {
            const Nodo& nodo = par.second;
            archivo << "    {\"id\": \"" << escaparJSON(nodo.id) << "\", \"name\": \""
                    << escaparJSON(nodo.nombre) << "\", \"department\": \""
                    << escaparJSON(nodo.departamento) << "\", \"lat\": " << formatearDouble(nodo.latitud)
                    << ", \"lon\": " << formatearDouble(nodo.longitud) << ", \"fuel_price_cop\": "
                    << formatearDouble(nodo.precio_gasolina) << ", \"active\": "
                    << (nodo.activo ? "true" : "false") << "}"
                    << (++indice < nodos.size() ? "," : "") << '\n';
        }
        archivo << "  ],\n  \"edges\": [\n";
        for (std::size_t i = 0; i < aristas.size(); ++i) {
            const Arista& arista = aristas[i];
            archivo << "    {\"from\": \"" << escaparJSON(arista.origen) << "\", \"to\": \""
                    << escaparJSON(arista.destino) << "\", \"distance_km\": "
                    << formatearDouble(arista.distancia_km) << ", \"time_hours\": " << formatearDouble(arista.tiempo_horas)
                    << ", \"toll_cost_cop\": " << formatearDouble(arista.peaje_cop)
                    << ", \"fuel_cost_cop\": " << formatearDouble(arista.costo_combustible_cop)
                    << ", \"active\": " << (arista.activa ? "true" : "false")
                    << ", \"category\": \"" << escaparJSON(arista.categoria)
                    << "\", \"validated\": " << (arista.validada ? "true" : "false")
                    << ", \"source\": \"" << escaparJSON(arista.fuente)
                    << "\", \"researcher\": \"" << escaparJSON(arista.investigador) << "\"}"
                    << (i + 1 < aristas.size() ? "," : "") << '\n';
        }
        archivo << "  ]\n}\n";
        if (!archivo) {
            std::cerr << "Ocurrió un error al escribir el archivo JSON: " << ruta << '\n';
            return false;
        }
        std::cout << "Grafo guardado en: " << ruta << '\n';
        return true;
    }

void Grafo::iniciarVacio() {
        nodos.clear();
        aristas.clear();
    }

void Grafo::mostrarResumenCarga() const {
        const std::size_t desactivadas = static_cast<std::size_t>(std::count_if(
            aristas.begin(), aristas.end(), [](const Arista& arista) { return !arista.activa; }));
        std::cout << "Resumen de carga:\n"
                  << "  Total de nodos: " << nodos.size() << '\n'
                  << "  Aristas activas: " << aristas.size() - desactivadas << '\n'
                  << "  Aristas desactivadas: " << desactivadas << '\n';
    }

const std::map<std::string, Nodo>& Grafo::getNodos() const { return nodos; }

const std::vector<Arista>& Grafo::getAristas() const { return aristas; }

std::vector<Arista>::iterator Grafo::buscarArista(const std::string& origen, const std::string& destino) {
        return std::find_if(aristas.begin(), aristas.end(), [&origen, &destino](const Arista& arista) {
            return arista.origen == origen && arista.destino == destino;
        });
    }
