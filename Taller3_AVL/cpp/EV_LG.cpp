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
#include <iomanip>
#include <iostream>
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
        } else if (opcion != 0) {
            std::cout << "Opcion no valida.\n";
        }
    }

    std::cout << "Fin de la prueba.\n";
    return 0;
}
