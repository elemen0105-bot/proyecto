#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>

// ============================================================
// UTILIDADES: texto, validaciones y lectura de teclado
// ============================================================
// Funciones auxiliares: manejo de texto, validaciones y lectura segura desde teclado.


// Criterio usado para ordenar y buscar contactos.
enum Criterio { POR_NOMBRE = 1, POR_TELEFONO = 2 };

// Convierte un texto a minusculas (para comparar sin distinguir mayusculas).
inline std::string aMinusculas(const std::string& texto) {
    std::string r = texto;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)std::tolower((unsigned char)r[i]);
    return r;
}

// Quita espacios al inicio y al final.
inline std::string recortar(const std::string& texto) {
    size_t i = 0, j = texto.size();
    while (i < j && std::isspace((unsigned char)texto[i])) i++;
    while (j > i && std::isspace((unsigned char)texto[j - 1])) j--;
    return texto.substr(i, j - i);
}

// Compara dos textos ignorando mayusculas: <0 si a<b, 0 si iguales, >0 si a>b.
inline int compararTexto(const std::string& a, const std::string& b) {
    return aMinusculas(a).compare(aMinusculas(b));
}

// Indica si 'texto' contiene 'parte' (sin distinguir mayusculas).
inline bool contiene(const std::string& texto, const std::string& parte) {
    return aMinusculas(texto).find(aMinusculas(parte)) != std::string::npos;
}

// Telefono valido: solo digitos, entre 8 y 15.
inline bool esTelefonoValido(const std::string& t) {
    if (t.size() < 8 || t.size() > 15) return false;
    for (size_t i = 0; i < t.size(); i++)
        if (!std::isdigit((unsigned char)t[i])) return false;
    return true;
}

// Correo valido: sin espacios, una sola '@' y un '.' despues de la '@'.
inline bool esCorreoValido(const std::string& c) {
    size_t arrobas = 0, pos = std::string::npos;
    for (size_t i = 0; i < c.size(); i++) {
        if (std::isspace((unsigned char)c[i])) return false;
        if (c[i] == '@') { arrobas++; pos = i; }
    }
    if (arrobas != 1 || pos == 0) return false;
    size_t punto = c.find('.', pos + 2);          // al menos un caracter entre '@' y '.'
    return punto != std::string::npos && punto + 1 < c.size();
}

// Lee una linea completa. Si se cierra la entrada (Ctrl+D / Ctrl+Z) termina el programa.
inline std::string leerLinea(const std::string& mensaje) {
    std::string linea;
    std::cout << mensaje;
    if (!std::getline(std::cin, linea)) {
        std::cout << "\nEntrada finalizada. Hasta luego.\n";
        std::exit(0);
    }
    return recortar(linea);
}

// Lee un entero dentro de [minimo, maximo]; repite hasta que sea valido.
inline int leerOpcion(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        std::string s = leerLinea(mensaje);
        bool ok = !s.empty() && s.size() <= 6;
        for (size_t i = 0; ok && i < s.size(); i++)
            if (!std::isdigit((unsigned char)s[i])) ok = false;
        if (ok) {
            int n = std::atoi(s.c_str());
            if (n >= minimo && n <= maximo) return n;
        }
        std::cout << "  Opcion invalida. Digite un numero entre " << minimo
                  << " y " << maximo << ".\n";
    }
}

// ============================================================
// CONTACTO: registro de la agenda
// ============================================================
// Registro basico de la agenda: nombre, telefono y correo electronico.


struct Contacto {
    std::string nombre;
    std::string telefono;
    std::string correo;
};

// Devuelve el campo que se usa como clave segun el criterio.
inline const std::string& claveDe(const Contacto& c, int criterio) {
    return (criterio == POR_TELEFONO) ? c.telefono : c.nombre;
}

inline void mostrarContacto(const Contacto& c) {
    std::cout << c.nombre << " | Tel: " << c.telefono << " | Correo: " << c.correo;
}

// ============================================================
// ARREGLO DINAMICO (almacenamiento principal)
// ============================================================
// Arreglo dinamico implementado desde cero (reemplaza a std::vector).
// Es el almacenamiento principal de la agenda. Duplica su capacidad al llenarse.


class ArregloDinamico {
private:
    Contacto* datos;
    int cantidad;
    int capacidad;

    // Evita copias superficiales (el arreglo maneja memoria propia).
    ArregloDinamico(const ArregloDinamico&);
    ArregloDinamico& operator=(const ArregloDinamico&);

    void crecer() {
        int nuevaCapacidad = capacidad * 2;
        Contacto* nuevo = new Contacto[nuevaCapacidad];
        for (int i = 0; i < cantidad; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCapacidad;
    }

public:
    ArregloDinamico() : datos(new Contacto[4]), cantidad(0), capacidad(4) {}
    ~ArregloDinamico() { delete[] datos; }

    int tamano() const { return cantidad; }
    bool estaVacio() const { return cantidad == 0; }

    void agregar(const Contacto& c) {
        if (cantidad == capacidad) crecer();
        datos[cantidad++] = c;
    }

    // Acceso por posicion (0 .. tamano()-1).
    Contacto& en(int i) { return datos[i]; }
    const Contacto& en(int i) const { return datos[i]; }

    void vaciar() { cantidad = 0; }
};

// ============================================================
// LISTA ENLAZADA (eliminacion de contactos)
// ============================================================
// Lista simplemente enlazada implementada desde cero (reemplaza a std::list).
// Se usa para simular la operacion de eliminacion de contactos.


class ListaEnlazada {
private:
    struct Nodo {
        Contacto dato;
        Nodo* siguiente;
        Nodo(const Contacto& c) : dato(c), siguiente(0) {}
    };
    Nodo* cabeza;
    Nodo* cola;
    int cantidad;

    ListaEnlazada(const ListaEnlazada&);
    ListaEnlazada& operator=(const ListaEnlazada&);

public:
    ListaEnlazada() : cabeza(0), cola(0), cantidad(0) {}
    ~ListaEnlazada() {
        while (cabeza != 0) {
            Nodo* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    int tamano() const { return cantidad; }

    void insertarFinal(const Contacto& c) {
        Nodo* nuevo = new Nodo(c);
        if (cabeza == 0) cabeza = cola = nuevo;
        else { cola->siguiente = nuevo; cola = nuevo; }
        cantidad++;
    }

    // Elimina el nodo en la posicion 'indice' y entrega el contacto eliminado.
    bool eliminarEn(int indice, Contacto& eliminado) {
        if (indice < 0 || indice >= cantidad) return false;
        Nodo* previo = 0;
        Nodo* actual = cabeza;
        for (int i = 0; i < indice; i++) { previo = actual; actual = actual->siguiente; }
        if (previo == 0) cabeza = actual->siguiente;
        else previo->siguiente = actual->siguiente;
        if (actual == cola) cola = previo;
        eliminado = actual->dato;
        delete actual;
        cantidad--;
        return true;
    }

    // Recorre la lista y copia cada contacto a una estructura destino.
    template <typename Destino>
    void copiarA(Destino& destino) const {
        for (Nodo* p = cabeza; p != 0; p = p->siguiente) destino.agregar(p->dato);
    }
};

// ============================================================
// PILA (historial de operaciones)
// ============================================================
// Pila (LIFO) implementada desde cero con nodos enlazados (reemplaza a std::stack).
// Registra el historial de operaciones: la ultima operacion queda en el tope.


struct Operacion {
    std::string tipo;      // "AGREGAR" o "ELIMINAR"
    Contacto contacto;
};

class Pila {
private:
    struct Nodo {
        Operacion dato;
        Nodo* abajo;
        Nodo(const Operacion& o, Nodo* a) : dato(o), abajo(a) {}
    };
    Nodo* tope;
    int cantidad;

    Pila(const Pila&);
    Pila& operator=(const Pila&);

public:
    Pila() : tope(0), cantidad(0) {}
    ~Pila() { while (!estaVacia()) { Operacion o; pop(o); } }

    bool estaVacia() const { return tope == 0; }
    int tamano() const { return cantidad; }

    void push(const Operacion& o) {
        tope = new Nodo(o, tope);
        cantidad++;
    }

    bool pop(Operacion& salida) {
        if (tope == 0) return false;
        Nodo* temp = tope;
        salida = temp->dato;
        tope = temp->abajo;
        delete temp;
        cantidad--;
        return true;
    }

    // Muestra desde el tope hacia abajo (ultima operacion primero) sin modificar la pila.
    void mostrarDesdeTope() const {
        int n = 1;
        for (Nodo* p = tope; p != 0; p = p->abajo, n++) {
            std::cout << "  " << n << ". [" << p->dato.tipo << "] ";
            mostrarContacto(p->dato.contacto);
            std::cout << "\n";
        }
    }
};

// ============================================================
// COLA (contactos pendientes)
// ============================================================
// Cola (FIFO) implementada desde cero con nodos enlazados
// Guarda los contactos pendientes de agregar al arreglo principal.


class Cola {
private:
    struct Nodo {
        Contacto dato;
        Nodo* siguiente;
        Nodo(const Contacto& c) : dato(c), siguiente(0) {}
    };
    Nodo* frente;
    Nodo* final;
    int cantidad;

    Cola(const Cola&);
    Cola& operator=(const Cola&);

public:
    Cola() : frente(0), final(0), cantidad(0) {}
    ~Cola() { Contacto c; while (desencolar(c)) {} }

    bool estaVacia() const { return frente == 0; }
    int tamano() const { return cantidad; }

    void encolar(const Contacto& c) {
        Nodo* nuevo = new Nodo(c);
        if (final == 0) frente = final = nuevo;
        else { final->siguiente = nuevo; final = nuevo; }
        cantidad++;
    }

    bool desencolar(Contacto& salida) {
        if (frente == 0) return false;
        Nodo* temp = frente;
        salida = temp->dato;
        frente = frente->siguiente;
        if (frente == 0) final = 0;
        delete temp;
        cantidad--;
        return true;
    }

    // Muestra del frente al final sin modificar la cola.
    void mostrar() const {
        int n = 1;
        for (Nodo* p = frente; p != 0; p = p->siguiente, n++) {
            std::cout << "  " << n << ". ";
            mostrarContacto(p->dato);
            std::cout << "\n";
        }
    }
};

// ============================================================
// ARBOL BINARIO DE BUSQUEDA (contactos por nombre)
// ============================================================
// Arbol binario de busqueda (BST) implementado desde cero, ordenado por nombre.


class ArbolBST {
private:
    struct Nodo {
        Contacto dato;
        Nodo* izquierdo;
        Nodo* derecho;
        Nodo(const Contacto& c) : dato(c), izquierdo(0), derecho(0) {}
    };
    Nodo* raiz;
    int cantidad;

    ArbolBST(const ArbolBST&);
    ArbolBST& operator=(const ArbolBST&);

    // Menores (por nombre) a la izquierda; iguales o mayores a la derecha.
    void insertar(Nodo*& nodo, const Contacto& c) {
        if (nodo == 0) nodo = new Nodo(c);
        else if (compararTexto(c.nombre, nodo->dato.nombre) < 0) insertar(nodo->izquierdo, c);
        else insertar(nodo->derecho, c);
    }

    void liberar(Nodo* nodo) {
        if (nodo == 0) return;
        liberar(nodo->izquierdo);
        liberar(nodo->derecho);
        delete nodo;
    }

    // Recorrido inorden: izquierdo, raiz, derecho (queda ordenado por nombre).
    void inorden(const Nodo* nodo, int& n) const {
        if (nodo == 0) return;
        inorden(nodo->izquierdo, n);
        std::cout << "  " << ++n << ". "; mostrarContacto(nodo->dato); std::cout << "\n";
        inorden(nodo->derecho, n);
    }

    // Recorrido preorden: raiz, izquierdo, derecho (muestra la estructura del arbol).
    void preorden(const Nodo* nodo, int& n) const {
        if (nodo == 0) return;
        std::cout << "  " << ++n << ". "; mostrarContacto(nodo->dato); std::cout << "\n";
        preorden(nodo->izquierdo, n);
        preorden(nodo->derecho, n);
    }

public:
    ArbolBST() : raiz(0), cantidad(0) {}
    ~ArbolBST() { liberar(raiz); }

    int tamano() const { return cantidad; }
    void insertar(const Contacto& c) { insertar(raiz, c); cantidad++; }
    void mostrarInorden() const { int n = 0; inorden(raiz, n); }
    void mostrarPreorden() const { int n = 0; preorden(raiz, n); }
};

// ============================================================
// ALGORITMOS: ordenamiento y busquedas
// ============================================================
// Algoritmos propios de ordenamiento y busqueda sobre el arreglo dinamico.


// Ordenamiento por insercion (propio). Ordena por nombre o telefono, ascendente.
inline void ordenarPorInsercion(ArregloDinamico& a, int criterio) {
    for (int i = 1; i < a.tamano(); i++) {
        Contacto actual = a.en(i);
        int j = i - 1;
        while (j >= 0 && compararTexto(claveDe(a.en(j), criterio), claveDe(actual, criterio)) > 0) {
            a.en(j + 1) = a.en(j);
            j--;
        }
        a.en(j + 1) = actual;
    }
}

// Busqueda secuencial: recorre todo el arreglo y guarda en 'indices' las posiciones
// cuyo campo CONTIENE el texto buscado. Devuelve cuantas coincidencias hubo.
// 'indices' debe tener espacio para a.tamano() enteros.
inline int busquedaSecuencial(const ArregloDinamico& a, const std::string& texto,
                              int criterio, int* indices) {
    int encontrados = 0;
    for (int i = 0; i < a.tamano(); i++)
        if (contiene(claveDe(a.en(i), criterio), texto))
            indices[encontrados++] = i;
    return encontrados;
}

// Busqueda binaria iterativa: el arreglo DEBE estar ordenado por el mismo criterio.
// Busca coincidencia exacta (sin distinguir mayusculas). Devuelve la posicion o -1.
inline int busquedaBinaria(const ArregloDinamico& a, const std::string& texto, int criterio) {
    int bajo = 0, alto = a.tamano() - 1;
    while (bajo <= alto) {
        int medio = bajo + (alto - bajo) / 2;
        int cmp = compararTexto(claveDe(a.en(medio), criterio), texto);
        if (cmp == 0) return medio;
        if (cmp < 0) bajo = medio + 1;
        else alto = medio - 1;
    }
    return -1;
}

// ============================================================
// PROGRAMA PRINCIPAL
// ============================================================
using namespace std;

// ---------- Auxiliares ----------

// Devuelve la posicion de un contacto con ese telefono, o -1 si no existe.
int posicionDeTelefono(const ArregloDinamico& agenda, const string& telefono) {
    for (int i = 0; i < agenda.tamano(); i++)
        if (agenda.en(i).telefono == telefono) return i;
    return -1;
}

// Pide los datos de un contacto validando cada campo. Devuelve el contacto listo.
Contacto pedirContacto(const ArregloDinamico& agenda) {
    Contacto c;
    do {
        c.nombre = leerLinea("  Nombre: ");
        if (c.nombre.empty()) cout << "  El nombre no puede estar vacio.\n";
    } while (c.nombre.empty());

    while (true) {
        c.telefono = leerLinea("  Telefono (solo digitos, 8 a 15): ");
        if (!esTelefonoValido(c.telefono))
            cout << "  Telefono invalido.\n";
        else if (posicionDeTelefono(agenda, c.telefono) != -1)
            cout << "  Ya existe un contacto con ese telefono.\n";
        else break;
    }

    do {
        c.correo = leerLinea("  Correo electronico: ");
        if (!esCorreoValido(c.correo)) cout << "  Correo invalido (ejemplo: nombre@dominio.com).\n";
    } while (!esCorreoValido(c.correo));
    return c;
}

int pedirCriterio() {
    cout << "  1. Por nombre\n  2. Por telefono\n";
    return leerOpcion("  Criterio: ", 1, 2);
}

void registrarOperacion(Pila& historial, const string& tipo, const Contacto& c) {
    Operacion op;
    op.tipo = tipo;
    op.contacto = c;
    historial.push(op);
}

void mostrarLista(const ArregloDinamico& agenda) {
    for (int i = 0; i < agenda.tamano(); i++) {
        cout << "  " << (i + 1) << ". ";
        mostrarContacto(agenda.en(i));
        cout << "\n";
    }
}

// ---------- Opciones del menu ----------

void agregarContacto(ArregloDinamico& agenda, Pila& historial) {
    cout << "\n--- Agregar contacto ---\n";
    Contacto c = pedirContacto(agenda);
    agenda.agregar(c);
    registrarOperacion(historial, "AGREGAR", c);
    cout << "  Contacto agregado.\n";
}

void listarContactos(ArregloDinamico& agenda) {
    cout << "\n--- Listar contactos ---\n";
    if (agenda.estaVacio()) { cout << "  La agenda esta vacia.\n"; return; }
    int criterio = pedirCriterio();
    ordenarPorInsercion(agenda, criterio);
    cout << "\n  Contactos ordenados " << (criterio == POR_NOMBRE ? "por nombre" : "por telefono")
         << " (" << agenda.tamano() << "):\n";
    mostrarLista(agenda);
}

void buscarContacto(ArregloDinamico& agenda) {
    cout << "\n--- Buscar contacto ---\n";
    if (agenda.estaVacio()) { cout << "  La agenda esta vacia.\n"; return; }
    cout << "  1. Busqueda secuencial (coincidencia parcial)\n"
         << "  2. Busqueda binaria (coincidencia exacta)\n";
    int algoritmo = leerOpcion("  Algoritmo: ", 1, 2);
    int criterio = pedirCriterio();
    string texto = leerLinea("  Texto a buscar: ");
    if (texto.empty()) { cout << "  Debe escribir un texto.\n"; return; }

    if (algoritmo == 1) {
        int* indices = new int[agenda.tamano()];
        int n = busquedaSecuencial(agenda, texto, criterio, indices);
        if (n == 0) cout << "  Sin resultados.\n";
        else {
            cout << "  " << n << " resultado(s):\n";
            for (int i = 0; i < n; i++) { cout << "   - "; mostrarContacto(agenda.en(indices[i])); cout << "\n"; }
        }
        delete[] indices;
    } else {
        // La busqueda binaria exige el arreglo ordenado por el mismo criterio.
        ordenarPorInsercion(agenda, criterio);
        int pos = busquedaBinaria(agenda, texto, criterio);
        if (pos == -1) cout << "  Sin resultados.\n";
        else { cout << "  Encontrado en la posicion " << (pos + 1) << ": "; mostrarContacto(agenda.en(pos)); cout << "\n"; }
    }
}

// La eliminacion se simula con una lista enlazada: se copia el arreglo a la lista,
// se elimina el nodo elegido y se reconstruye el arreglo principal desde la lista.
void eliminarContacto(ArregloDinamico& agenda, Pila& historial) {
    cout << "\n--- Eliminar contacto ---\n";
    if (agenda.estaVacio()) { cout << "  La agenda esta vacia.\n"; return; }
    mostrarLista(agenda);
    int numero = leerOpcion("  Numero del contacto a eliminar (0 = cancelar): ", 0, agenda.tamano());
    if (numero == 0) { cout << "  Operacion cancelada.\n"; return; }

    ListaEnlazada lista;
    for (int i = 0; i < agenda.tamano(); i++) lista.insertarFinal(agenda.en(i));

    Contacto eliminado;
    lista.eliminarEn(numero - 1, eliminado);

    agenda.vaciar();
    lista.copiarA(agenda);

    registrarOperacion(historial, "ELIMINAR", eliminado);
    cout << "  Contacto eliminado: " << eliminado.nombre << "\n";
}

void verHistorial(const Pila& historial) {
    cout << "\n--- Historial de operaciones (la ultima primero) ---\n";
    if (historial.estaVacia()) cout << "  Aun no hay operaciones.\n";
    else historial.mostrarDesdeTope();
}

void gestionarCola(Cola& pendientes, ArregloDinamico& agenda, Pila& historial) {
    int opcion;
    do {
        cout << "\n--- Contactos pendientes (" << pendientes.tamano() << " en cola) ---\n"
             << "  1. Encolar contacto pendiente\n"
             << "  2. Ver cola\n"
             << "  3. Transferir pendientes a la agenda\n"
             << "  0. Volver\n";
        opcion = leerOpcion("  Opcion: ", 0, 3);
        if (opcion == 1) {
            // Se valida contra la agenda; tambien contra lo ya encolado al transferir.
            Contacto c = pedirContacto(agenda);
            pendientes.encolar(c);
            cout << "  Contacto encolado.\n";
        } else if (opcion == 2) {
            if (pendientes.estaVacia()) cout << "  La cola esta vacia.\n";
            else pendientes.mostrar();
        } else if (opcion == 3) {
            if (pendientes.estaVacia()) { cout << "  No hay pendientes.\n"; continue; }
            int pasados = 0, omitidos = 0;
            Contacto c;
            while (pendientes.desencolar(c)) {
                if (posicionDeTelefono(agenda, c.telefono) != -1) {
                    cout << "  Omitido (telefono repetido): " << c.nombre << "\n";
                    omitidos++;
                } else {
                    agenda.agregar(c);
                    registrarOperacion(historial, "AGREGAR", c);
                    pasados++;
                }
            }
            cout << "  Transferidos: " << pasados << " | Omitidos: " << omitidos << "\n";
        }
    } while (opcion != 0);
}

void mostrarArbol(const ArregloDinamico& agenda) {
    cout << "\n--- Arbol de contactos (BST por nombre) ---\n";
    if (agenda.estaVacio()) { cout << "  La agenda esta vacia.\n"; return; }
    ArbolBST arbol;
    for (int i = 0; i < agenda.tamano(); i++) arbol.insertar(agenda.en(i));
    cout << "  1. Recorrido inorden (ordenado por nombre)\n  2. Recorrido preorden\n";
    int tipo = leerOpcion("  Recorrido: ", 1, 2);
    cout << "\n";
    if (tipo == 1) arbol.mostrarInorden();
    else arbol.mostrarPreorden();
}

// ---------- Programa principal ----------

int main() {
    ArregloDinamico agenda;
    Pila historial;
    Cola pendientes;

    int opcion;
    do {
        cout << "\n=========== AGENDA DE CONTACTOS ===========\n"
             << " 1. Agregar contacto\n"
             << " 2. Listar contactos (ordenados)\n"
             << " 3. Buscar contacto\n"
             << " 4. Eliminar contacto\n"
             << " 5. Historial de operaciones\n"
             << " 6. Cola de contactos pendientes\n"
             << " 7. Arbol de contactos (BST)\n"
             << " 0. Salir\n"
             << "===========================================\n";
        opcion = leerOpcion("Seleccione una opcion: ", 0, 7);
        switch (opcion) {
            case 1: agregarContacto(agenda, historial); break;
            case 2: listarContactos(agenda); break;
            case 3: buscarContacto(agenda); break;
            case 4: eliminarContacto(agenda, historial); break;
            case 5: verHistorial(historial); break;
            case 6: gestionarCola(pendientes, agenda, historial); break;
            case 7: mostrarArbol(agenda); break;
            case 0: cout << "\nHasta luego.\n"; break;
        }
    } while (opcion != 0);
    return 0;
}
