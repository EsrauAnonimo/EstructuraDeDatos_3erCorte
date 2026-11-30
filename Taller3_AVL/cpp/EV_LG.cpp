/*
 * ============================================================
 *  Universidad Popular del Cesar
 *  Facultad de Ingeniería y Tecnológicas
 *  Ingeniería de Sistemas — Estructura de Datos
 *  Taller 3: Programa de Aprendizaje de Árboles (AVL)
 *  Archivo: EV_LG.cpp
 *  Integrantes: E.V. y L.G.
 *  Periodo: 2026-2
 * ============================================================
 */

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum TipoRotacion { NINGUNA, LL, RR, LR, RL };

struct Nodo {
    int clave;
    std::string valor;
    bool activo;
    int altura;
    Nodo* izq;
    Nodo* der;

    Nodo(int k, const std::string& v)
        : clave(k), valor(v), activo(true), altura(1), izq(nullptr), der(nullptr) {}
};

class ArbolAVL {
private:
    struct RegistroJSON {
        int clave;
        std::string valor;
        bool activo;
    };

    Nodo* raiz;
    std::vector<std::string> logRotaciones;

    int altura(Nodo* n) const {
        return n == nullptr ? 0 : n->altura;
    }

    int factorBalance(Nodo* n) const {
        return n == nullptr ? 0 : altura(n->izq) - altura(n->der);
    }

    void actualizarAltura(Nodo* n) {
        if (n != nullptr) {
            n->altura = 1 + std::max(altura(n->izq), altura(n->der));
        }
    }

    Nodo* rotarDerecha(Nodo* y) {
        Nodo* x = y->izq;
        Nodo* subarbol = x->der;

        x->der = y;
        y->izq = subarbol;

        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    Nodo* rotarIzquierda(Nodo* x) {
        Nodo* y = x->der;
        Nodo* subarbol = y->izq;

        y->izq = x;
        x->der = subarbol;

        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    Nodo* rebalancear(Nodo* n) {
        if (n == nullptr) {
            return nullptr;
        }

        actualizarAltura(n);
        const int balance = factorBalance(n);

        if (balance > 1) {
            if (factorBalance(n->izq) >= 0) {
                logRotaciones.push_back("Rotacion LL en nodo " + std::to_string(n->clave));
                return rotarDerecha(n);
            }

            logRotaciones.push_back("Rotacion LR en nodo " + std::to_string(n->clave));
            n->izq = rotarIzquierda(n->izq);
            return rotarDerecha(n);
        }

        if (balance < -1) {
            if (factorBalance(n->der) <= 0) {
                logRotaciones.push_back("Rotacion RR en nodo " + std::to_string(n->clave));
                return rotarIzquierda(n);
            }

            logRotaciones.push_back("Rotacion RL en nodo " + std::to_string(n->clave));
            n->der = rotarDerecha(n->der);
            return rotarIzquierda(n);
        }

        return n;
    }

    Nodo* insertarRec(Nodo* n, int clave, const std::string& valor) {
        if (n == nullptr) {
            return new Nodo(clave, valor);
        }

        if (clave < n->clave) {
            n->izq = insertarRec(n->izq, clave, valor);
        } else if (clave > n->clave) {
            n->der = insertarRec(n->der, clave, valor);
        } else {
            return n;
        }

        return rebalancear(n);
    }

    Nodo* minimo(Nodo* n) const {
        while (n != nullptr && n->izq != nullptr) {
            n = n->izq;
        }
        return n;
    }

    Nodo* eliminarRec(Nodo* n, int clave, bool& eliminado) {
        if (n == nullptr) {
            return nullptr;
        }

        if (clave < n->clave) {
            n->izq = eliminarRec(n->izq, clave, eliminado);
        } else if (clave > n->clave) {
            n->der = eliminarRec(n->der, clave, eliminado);
        } else {
            eliminado = true;
            if (n->izq == nullptr || n->der == nullptr) {
                Nodo* hijo = n->izq != nullptr ? n->izq : n->der;
                delete n;
                return hijo;
            }

            // Se reemplaza por el menor del subarbol derecho para mantener el orden BST.
            Nodo* sucesor = minimo(n->der);
            n->clave = sucesor->clave;
            n->valor = sucesor->valor;
            n->activo = sucesor->activo;
            bool sucesorEliminado = false;
            n->der = eliminarRec(n->der, sucesor->clave, sucesorEliminado);
        }

        return rebalancear(n);
    }

    Nodo* buscarNodo(Nodo* n, int clave) const {
        while (n != nullptr && n->clave != clave) {
            n = clave < n->clave ? n->izq : n->der;
        }
        return n;
    }

    void liberar(Nodo* n) {
        if (n != nullptr) {
            liberar(n->izq);
            liberar(n->der);
            delete n;
        }
    }

    void preOrdenRec(Nodo* n, std::vector<std::pair<int, bool>>& resultado) const {
        if (n != nullptr) {
            resultado.emplace_back(n->clave, n->activo);
            preOrdenRec(n->izq, resultado);
            preOrdenRec(n->der, resultado);
        }
    }

    void inOrdenRec(Nodo* n, std::vector<std::pair<int, bool>>& resultado) const {
        if (n != nullptr) {
            inOrdenRec(n->izq, resultado);
            resultado.emplace_back(n->clave, n->activo);
            inOrdenRec(n->der, resultado);
        }
    }

    void postOrdenRec(Nodo* n, std::vector<std::pair<int, bool>>& resultado) const {
        if (n != nullptr) {
            postOrdenRec(n->izq, resultado);
            postOrdenRec(n->der, resultado);
            resultado.emplace_back(n->clave, n->activo);
        }
    }

    static std::vector<int> soloClaves(const std::vector<std::pair<int, bool>>& nodos) {
        std::vector<int> claves;
        claves.reserve(nodos.size());
        for (const auto& nodo : nodos) {
            claves.push_back(nodo.first);
        }
        return claves;
    }

    void guardarRec(std::ostream& out, Nodo* n, bool& primero) const {
        if (n == nullptr) {
            return;
        }
        if (!primero) {
            out << ",\n";
        }
        primero = false;
        out << "    {\"clave\": " << n->clave << ", \"valor\": \"";
        for (char caracter : n->valor) {
            switch (caracter) {
                case '"': out << "\\\""; break;
                case '\\': out << "\\\\"; break;
                case '\b': out << "\\b"; break;
                case '\f': out << "\\f"; break;
                case '\n': out << "\\n"; break;
                case '\r': out << "\\r"; break;
                case '\t': out << "\\t"; break;
                default:
                    if (static_cast<unsigned char>(caracter) < 0x20) {
                        const char digitos[] = "0123456789abcdef";
                        const unsigned char codigo = static_cast<unsigned char>(caracter);
                        out << "\\u00" << digitos[codigo >> 4] << digitos[codigo & 0x0F];
                    } else {
                        out << caracter;
                    }
            }
        }
        out << "\", \"activo\": " << (n->activo ? "true" : "false") << '}';
        guardarRec(out, n->izq, primero);
        guardarRec(out, n->der, primero);
    }

    static void saltarEspacios(const std::string& texto, std::size_t& posicion) {
        while (posicion < texto.size()
               && std::isspace(static_cast<unsigned char>(texto[posicion])) != 0) {
            ++posicion;
        }
    }

    static bool consumir(const std::string& texto, std::size_t& posicion, char esperado) {
        saltarEspacios(texto, posicion);
        if (posicion >= texto.size() || texto[posicion] != esperado) {
            return false;
        }
        ++posicion;
        return true;
    }

    static bool leerHex4(const std::string& texto, std::size_t& posicion,
                         unsigned int& codigo) {
        if (posicion + 4 > texto.size()) return false;
        codigo = 0;
        for (int i = 0; i < 4; ++i) {
            const char digito = texto[posicion++];
            codigo <<= 4;
            if (digito >= '0' && digito <= '9') codigo += static_cast<unsigned int>(digito - '0');
            else if (digito >= 'a' && digito <= 'f') codigo += static_cast<unsigned int>(digito - 'a' + 10);
            else if (digito >= 'A' && digito <= 'F') codigo += static_cast<unsigned int>(digito - 'A' + 10);
            else return false;
        }
        return true;
    }

    static void agregarUTF8(std::string& resultado, unsigned int codigo) {
        if (codigo <= 0x7F) {
            resultado.push_back(static_cast<char>(codigo));
        } else if (codigo <= 0x7FF) {
            resultado.push_back(static_cast<char>(0xC0 | (codigo >> 6)));
            resultado.push_back(static_cast<char>(0x80 | (codigo & 0x3F)));
        } else if (codigo <= 0xFFFF) {
            resultado.push_back(static_cast<char>(0xE0 | (codigo >> 12)));
            resultado.push_back(static_cast<char>(0x80 | ((codigo >> 6) & 0x3F)));
            resultado.push_back(static_cast<char>(0x80 | (codigo & 0x3F)));
        } else {
            resultado.push_back(static_cast<char>(0xF0 | (codigo >> 18)));
            resultado.push_back(static_cast<char>(0x80 | ((codigo >> 12) & 0x3F)));
            resultado.push_back(static_cast<char>(0x80 | ((codigo >> 6) & 0x3F)));
            resultado.push_back(static_cast<char>(0x80 | (codigo & 0x3F)));
        }
    }

    static bool leerCadenaJSON(const std::string& texto, std::size_t& posicion,
                               std::string& resultado) {
        if (!consumir(texto, posicion, '"')) {
            return false;
        }
        resultado.clear();
        while (posicion < texto.size()) {
            const char caracter = texto[posicion++];
            if (caracter == '"') {
                return true;
            }
            if (caracter != '\\') {
                if (static_cast<unsigned char>(caracter) < 0x20) {
                    return false;
                }
                resultado.push_back(caracter);
                continue;
            }
            if (posicion >= texto.size()) {
                return false;
            }
            const char escape = texto[posicion++];
            switch (escape) {
                case '"': resultado.push_back('"'); break;
                case '\\': resultado.push_back('\\'); break;
                case '/': resultado.push_back('/'); break;
                case 'b': resultado.push_back('\b'); break;
                case 'f': resultado.push_back('\f'); break;
                case 'n': resultado.push_back('\n'); break;
                case 'r': resultado.push_back('\r'); break;
                case 't': resultado.push_back('\t'); break;
                case 'u': {
                    unsigned int codigo = 0;
                    if (!leerHex4(texto, posicion, codigo)) return false;
                    if (codigo >= 0xD800 && codigo <= 0xDBFF) {
                        if (posicion + 2 > texto.size() || texto[posicion] != '\\'
                            || texto[posicion + 1] != 'u') return false;
                        posicion += 2;
                        unsigned int bajo = 0;
                        if (!leerHex4(texto, posicion, bajo) || bajo < 0xDC00 || bajo > 0xDFFF) {
                            return false;
                        }
                        codigo = 0x10000 + ((codigo - 0xD800) << 10) + (bajo - 0xDC00);
                    } else if (codigo >= 0xDC00 && codigo <= 0xDFFF) {
                        return false;
                    }
                    agregarUTF8(resultado, codigo);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    static bool leerEnteroJSON(const std::string& texto, std::size_t& posicion, int& valor) {
        saltarEspacios(texto, posicion);
        const std::size_t inicio = posicion;
        if (posicion < texto.size() && texto[posicion] == '-') {
            ++posicion;
        }
        const std::size_t inicioDigitos = posicion;
        while (posicion < texto.size() && texto[posicion] >= '0' && texto[posicion] <= '9') {
            ++posicion;
        }
        if (posicion == inicioDigitos) {
            return false;
        }
        try {
            std::size_t usados = 0;
            valor = std::stoi(texto.substr(inicio, posicion - inicio), &usados);
            return usados == posicion - inicio;
        } catch (...) {
            return false;
        }
    }

    static bool leerBooleanoJSON(const std::string& texto, std::size_t& posicion, bool& valor) {
        saltarEspacios(texto, posicion);
        if (texto.compare(posicion, 4, "true") == 0) {
            posicion += 4;
            valor = true;
            return true;
        }
        if (texto.compare(posicion, 5, "false") == 0) {
            posicion += 5;
            valor = false;
            return true;
        }
        return false;
    }

    static bool leerNodoJSON(const std::string& texto, std::size_t& posicion,
                             RegistroJSON& registro) {
        if (!consumir(texto, posicion, '{')) {
            return false;
        }
        bool tieneClave = false;
        bool tieneValor = false;
        bool tieneActivo = false;
        while (true) {
            saltarEspacios(texto, posicion);
            if (posicion < texto.size() && texto[posicion] == '}') {
                ++posicion;
                return tieneClave && tieneValor && tieneActivo;
            }
            std::string nombre;
            if (!leerCadenaJSON(texto, posicion, nombre) || !consumir(texto, posicion, ':')) {
                return false;
            }
            if (nombre == "clave" && !tieneClave) {
                tieneClave = leerEnteroJSON(texto, posicion, registro.clave);
                if (!tieneClave) return false;
            } else if (nombre == "valor" && !tieneValor) {
                tieneValor = leerCadenaJSON(texto, posicion, registro.valor);
                if (!tieneValor) return false;
            } else if (nombre == "activo" && !tieneActivo) {
                tieneActivo = leerBooleanoJSON(texto, posicion, registro.activo);
                if (!tieneActivo) return false;
            } else {
                return false;
            }
            saltarEspacios(texto, posicion);
            if (posicion < texto.size() && texto[posicion] == ',') {
                ++posicion;
                saltarEspacios(texto, posicion);
                if (posicion < texto.size() && texto[posicion] == '}') {
                    ++posicion;
                    return tieneClave && tieneValor && tieneActivo;
                }
            } else if (posicion < texto.size() && texto[posicion] == '}') {
                ++posicion;
                return tieneClave && tieneValor && tieneActivo;
            } else {
                return false;
            }
        }
    }

    static bool analizarJSON(const std::string& texto, std::vector<RegistroJSON>& registros) {
        std::size_t posicion = 0;
        if (!consumir(texto, posicion, '{')) return false;
        bool tieneVersion = false;
        bool tieneNodos = false;
        while (true) {
            saltarEspacios(texto, posicion);
            if (posicion < texto.size() && texto[posicion] == '}') {
                ++posicion;
                break;
            }
            std::string nombre;
            if (!leerCadenaJSON(texto, posicion, nombre) || !consumir(texto, posicion, ':')) {
                return false;
            }
            if (nombre == "version" && !tieneVersion) {
                int version = 0;
                if (!leerEnteroJSON(texto, posicion, version) || version != 1) return false;
                tieneVersion = true;
            } else if (nombre == "nodos" && !tieneNodos) {
                if (!consumir(texto, posicion, '[')) return false;
                saltarEspacios(texto, posicion);
                if (posicion < texto.size() && texto[posicion] == ']') {
                    ++posicion;
                } else {
                    while (true) {
                        RegistroJSON registro{};
                        if (!leerNodoJSON(texto, posicion, registro)) return false;
                        for (const RegistroJSON& previo : registros) {
                            if (previo.clave == registro.clave) return false;
                        }
                        registros.push_back(registro);
                        saltarEspacios(texto, posicion);
                        if (posicion < texto.size() && texto[posicion] == ',') {
                            ++posicion;
                            saltarEspacios(texto, posicion);
                            if (posicion < texto.size() && texto[posicion] == ']') {
                                ++posicion;
                                break;
                            }
                        } else if (posicion < texto.size() && texto[posicion] == ']') {
                            ++posicion;
                            break;
                        } else {
                            return false;
                        }
                    }
                }
                tieneNodos = true;
            } else {
                return false;
            }
            saltarEspacios(texto, posicion);
            if (posicion < texto.size() && texto[posicion] == ',') {
                ++posicion;
                saltarEspacios(texto, posicion);
                if (posicion < texto.size() && texto[posicion] == '}') {
                    ++posicion;
                    break;
                }
            } else if (posicion < texto.size() && texto[posicion] == '}') {
                ++posicion;
                break;
            } else {
                return false;
            }
        }
        saltarEspacios(texto, posicion);
        return tieneVersion && tieneNodos && posicion == texto.size();
    }

    int contarRec(Nodo* n) const {
        return n == nullptr ? 0 : 1 + contarRec(n->izq) + contarRec(n->der);
    }

public:
    ArbolAVL() : raiz(nullptr) {}

    ~ArbolAVL() {
        liberar(raiz);
    }

    ArbolAVL(const ArbolAVL&) = delete;
    ArbolAVL& operator=(const ArbolAVL&) = delete;

    void insertar(int clave, const std::string& valor) {
        Nodo* existente = buscarNodo(raiz, clave);
        if (existente != nullptr) {
            const bool estabaActivo = existente->activo;
            existente->activo = true;
            existente->valor = valor;
            std::cout << "La clave " << clave
                      << (estabaActivo ? " ya existia; se actualizo el valor.\n"
                                       : " fue reactivada y se actualizo el valor.\n");
            return;
        }

        raiz = insertarRec(raiz, clave, valor);
        std::cout << "Clave " << clave << " insertada.\n";
    }

    Nodo* buscar(int clave) {
        Nodo* n = buscarNodo(raiz, clave);
        return n != nullptr && n->activo ? n : nullptr;
    }

    bool eliminar(int clave) {
        bool eliminado = false;
        raiz = eliminarRec(raiz, clave, eliminado);
        if (!eliminado) {
            std::cout << "La clave " << clave << " no existe.\n";
        }
        return eliminado;
    }

    bool desactivar(int clave) {
        Nodo* n = buscarNodo(raiz, clave);
        if (n == nullptr) {
            std::cout << "La clave " << clave << " no existe.\n";
            return false;
        }
        if (!n->activo) {
            std::cout << "La clave " << clave << " ya estaba inactiva.\n";
            return false;
        }
        n->activo = false;
        std::cout << "Clave " << clave << " desactivada.\n";
        return true;
    }

    bool activar(int clave) {
        Nodo* n = buscarNodo(raiz, clave);
        if (n == nullptr) {
            std::cout << "La clave " << clave << " no existe.\n";
            return false;
        }
        if (n->activo) {
            std::cout << "La clave " << clave << " ya estaba activa.\n";
            return false;
        }
        n->activo = true;
        std::cout << "Clave " << clave << " activada.\n";
        return true;
    }

    bool modificar(int claveVieja, int claveNueva, const std::string& valorNuevo) {
        Nodo* anterior = buscarNodo(raiz, claveVieja);
        if (anterior == nullptr) {
            std::cout << "La clave " << claveVieja << " no existe.\n";
            return false;
        }
        if (claveNueva == claveVieja) {
            anterior->valor = valorNuevo.empty() ? anterior->valor : valorNuevo;
            std::cout << "Valor de la clave " << claveVieja << " actualizado.\n";
            return true;
        }
        if (buscarNodo(raiz, claveNueva) != nullptr) {
            std::cout << "La clave nueva ya existe.\n";
            return false;
        }

        const std::string valorFinal = valorNuevo.empty() ? anterior->valor : valorNuevo;
        // Eliminar y reinsertar conserva las reglas BST al cambiar la clave.
        if (!eliminar(claveVieja)) {
            return false;
        }
        insertar(claveNueva, valorFinal);
        return true;
    }

    std::vector<int> preOrden() const {
        return soloClaves(preOrdenConEstado());
    }

    std::vector<int> inOrden() const {
        return soloClaves(inOrdenConEstado());
    }

    std::vector<int> postOrden() const {
        return soloClaves(postOrdenConEstado());
    }

    std::vector<std::pair<int, bool>> preOrdenConEstado() const {
        std::vector<std::pair<int, bool>> resultado;
        preOrdenRec(raiz, resultado);
        return resultado;
    }

    std::vector<std::pair<int, bool>> inOrdenConEstado() const {
        std::vector<std::pair<int, bool>> resultado;
        inOrdenRec(raiz, resultado);
        return resultado;
    }

    std::vector<std::pair<int, bool>> postOrdenConEstado() const {
        std::vector<std::pair<int, bool>> resultado;
        postOrdenRec(raiz, resultado);
        return resultado;
    }

    bool guardarJSON(const std::string& ruta) const {
        std::ofstream archivo(ruta, std::ios::binary);
        if (!archivo) {
            std::cout << "No se pudo abrir " << ruta << " para escritura.\n";
            return false;
        }
        archivo << "{\n  \"version\": 1,\n  \"nodos\": [\n";
        bool primero = true;
        guardarRec(archivo, raiz, primero);
        archivo << "\n  ]\n}\n";
        archivo.close();
        if (!archivo) {
            std::cout << "Error al escribir " << ruta << ".\n";
            return false;
        }
        return true;
    }

    bool cargarJSON(const std::string& ruta) {
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) {
            std::cout << "No se encontro " << ruta << ", se inicia vacio.\n";
            return false;
        }
        std::stringstream contenido;
        contenido << archivo.rdbuf();
        if (archivo.bad()) {
            std::cout << "Archivo " << ruta << " invalido, se inicia vacio.\n";
            return false;
        }

        std::vector<RegistroJSON> registros;
        if (!analizarJSON(contenido.str(), registros)) {
            std::cout << "Archivo " << ruta << " invalido, se inicia vacio.\n";
            return false;
        }

        liberar(raiz);
        raiz = nullptr;
        for (const RegistroJSON& registro : registros) {
            raiz = insertarRec(raiz, registro.clave, registro.valor);
            Nodo* insertado = buscarNodo(raiz, registro.clave);
            if (insertado != nullptr) {
                insertado->activo = registro.activo;
            }
        }
        limpiarLog();
        return true;
    }

    int cantidadNodos() const {
        return contarRec(raiz);
    }

    bool vacio() const {
        return raiz == nullptr;
    }

    int alturaArbol() const {
        return altura(raiz);
    }

    const std::vector<std::string>& getLogRotaciones() const {
        return logRotaciones;
    }

    void limpiarLog() {
        logRotaciones.clear();
    }

    Nodo* getRaiz() const {
        return raiz;
    }
};

int main() {
    ArbolAVL arbol;
    int opcion = -1;

    char respuestaCarga = '\0';
    while (respuestaCarga != 's' && respuestaCarga != 'S'
           && respuestaCarga != 'n' && respuestaCarga != 'N') {
        std::cout << "\u00bfDesea cargar los datos del archivo? (s/n): ";
        if (!(std::cin >> respuestaCarga)) {
            if (std::cin.eof()) {
                return 0;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
    }
    if (respuestaCarga == 's' || respuestaCarga == 'S') {
        if (arbol.cargarJSON("datos_avl.json")) {
            std::cout << "Datos cargados desde datos_avl.json ("
                      << arbol.cantidadNodos() << " nodos).\n";
        } else {
            std::cout << "No se pudo cargar. Se inicia con arbol vacio.\n";
        }
    } else {
        std::cout << "Se inicia sin datos.\n";
    }

    const auto leerClave = [](const std::string& mensaje, int& clave) {
        std::cout << mensaje;
        if (std::cin >> clave) {
            return true;
        }
        if (!std::cin.eof()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Clave no valida.\n";
        }
        return false;
    };

    const auto imprimirClaves = [](const std::string& titulo,
                                   const std::vector<int>& claves) {
        std::cout << titulo;
        for (int clave : claves) {
            std::cout << ' ' << clave;
        }
        std::cout << '\n';
    };

    while (opcion != 0) {
        std::cout << "\n=== PRUEBA NUCLEO AVL ===\n"
                  << "1) Insertar clave + valor\n"
                  << "2) Eliminar clave\n"
                  << "3) Desactivar clave\n"
                  << "4) Activar clave\n"
                  << "5) Buscar clave\n"
                  << "6) Modificar clave (vieja -> nueva con valor nuevo)\n"
                  << "7) Mostrar recorridos\n"
                  << "8) Mostrar altura del arbol\n"
                  << "9) Mostrar log de rotaciones\n"
                  << "10) Limpiar log\n"
                  << "11) Guardar en datos_avl.json\n"
                  << "12) Cargar desde datos_avl.json\n"
                  << "0) Salir\n"
                  << "Opcion: ";

        if (!(std::cin >> opcion)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada no valida.\n";
            continue;
        }

        if (opcion == 1) {
            int clave = 0;
            std::string valor;
            if (!leerClave("Clave: ", clave)) {
                continue;
            }
            std::cout << "Valor: ";
            std::cin >> std::ws;
            std::getline(std::cin, valor);
            arbol.insertar(clave, valor);
        } else if (opcion == 2) {
            int clave = 0;
            if (!leerClave("Clave a eliminar: ", clave)) {
                continue;
            }
            if (arbol.eliminar(clave)) {
                std::cout << "Clave " << clave << " eliminada.\n";
            }
        } else if (opcion == 3 || opcion == 4) {
            int clave = 0;
            if (!leerClave("Clave: ", clave)) {
                continue;
            }
            if (opcion == 3) {
                arbol.desactivar(clave);
            } else {
                arbol.activar(clave);
            }
        } else if (opcion == 5) {
            int clave = 0;
            if (!leerClave("Clave a buscar: ", clave)) {
                continue;
            }
            Nodo* encontrado = arbol.buscar(clave);
            if (encontrado != nullptr) {
                std::cout << "Encontrado: clave " << encontrado->clave
                          << ", valor " << encontrado->valor << ".\n";
            } else {
                std::cout << "La clave no existe o esta inactiva.\n";
            }
        } else if (opcion == 6) {
            int claveVieja = 0;
            int claveNueva = 0;
            if (!leerClave("Clave actual: ", claveVieja)
                || !leerClave("Clave nueva: ", claveNueva)) {
                continue;
            }
            std::string valorNuevo;
            std::cout << "Valor nuevo (vacio conserva el actual): ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, valorNuevo);
            arbol.modificar(claveVieja, claveNueva, valorNuevo);
        } else if (opcion == 7) {
            imprimirClaves("Pre-orden: ", arbol.preOrden());
            const std::vector<std::pair<int, bool>> inorden = arbol.inOrdenConEstado();
            std::cout << "In-orden:  ";
            for (const auto& nodo : inorden) {
                if (!nodo.second) {
                    std::cout << " [" << nodo.first << ']';
                } else {
                    std::cout << ' ' << nodo.first;
                }
            }
            std::cout << '\n';
            imprimirClaves("Post-orden:", arbol.postOrden());
        } else if (opcion == 8) {
            std::cout << "Altura del arbol: " << arbol.alturaArbol() << '\n';
        } else if (opcion == 9) {
            const std::vector<std::string>& log = arbol.getLogRotaciones();
            if (log.empty()) {
                std::cout << "No hay rotaciones registradas.\n";
            } else {
                for (const std::string& evento : log) {
                    std::cout << evento << '\n';
                }
            }
        } else if (opcion == 10) {
            arbol.limpiarLog();
            std::cout << "Log de rotaciones limpiado.\n";
        } else if (opcion == 11) {
            if (arbol.guardarJSON("datos_avl.json")) {
                std::cout << "Guardado correctamente (" << arbol.cantidadNodos()
                          << " nodos).\n";
            }
        } else if (opcion == 12) {
            if (arbol.cargarJSON("datos_avl.json")) {
                std::cout << "Datos cargados desde datos_avl.json ("
                          << arbol.cantidadNodos() << " nodos).\n";
            } else {
                std::cout << "No se pudo cargar. Se inicia con arbol vacio.\n";
            }
        } else if (opcion != 0) {
            std::cout << "Opcion no valida.\n";
        }
    }

    std::cout << "Fin de la prueba.\n";
    return 0;
}
