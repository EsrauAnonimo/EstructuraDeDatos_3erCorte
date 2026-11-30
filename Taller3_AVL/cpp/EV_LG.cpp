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

    while (opcion != 0) {
        std::cout << "\n=== PRUEBA NUCLEO AVL ===\n"
                  << "1) Insertar clave + valor\n"
                  << "2) Buscar clave\n"
                  << "3) Mostrar altura del arbol\n"
                  << "4) Mostrar log de rotaciones\n"
                  << "5) Limpiar log\n"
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
            std::cout << "Clave: ";
            if (!(std::cin >> clave)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Clave no valida.\n";
                continue;
            }
            std::cout << "Valor: ";
            std::cin >> std::ws;
            std::getline(std::cin, valor);
            arbol.insertar(clave, valor);
        } else if (opcion == 2) {
            int clave = 0;
            std::cout << "Clave a buscar: ";
            if (!(std::cin >> clave)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Clave no valida.\n";
                continue;
            }
            Nodo* encontrado = arbol.buscar(clave);
            if (encontrado != nullptr) {
                std::cout << "Encontrado: clave " << encontrado->clave
                          << ", valor " << encontrado->valor << ".\n";
            } else {
                std::cout << "La clave no existe o esta inactiva.\n";
            }
        } else if (opcion == 3) {
            std::cout << "Altura del arbol: " << arbol.alturaArbol() << '\n';
        } else if (opcion == 4) {
            const std::vector<std::string>& log = arbol.getLogRotaciones();
            if (log.empty()) {
                std::cout << "No hay rotaciones registradas.\n";
            } else {
                for (const std::string& evento : log) {
                    std::cout << evento << '\n';
                }
            }
        } else if (opcion == 5) {
            arbol.limpiarLog();
            std::cout << "Log de rotaciones limpiado.\n";
        } else if (opcion != 0) {
            std::cout << "Opcion no valida.\n";
        }
    }

    std::cout << "Fin de la prueba.\n";
    return 0;
}
