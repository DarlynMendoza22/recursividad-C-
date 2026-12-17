#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>

using namespace std;

struct Producto {
    int codigo;
    string nombre;
    double precio;
    int stock;
};

struct Categoria {
    string nombre;
    vector<Producto> productos;
    vector<Categoria> hijas;
};

Categoria crearCatalogo() {
    return Categoria{"Tienda", {}, {
        Categoria{"Electronica", {}, {
            Categoria{"Computadoras", {}, {
                Categoria{"Laptops", {
                    {1001, "Laptop Lenovo IdeaPad 15", 2399.90, 8},
                    {1004, "Laptop HP 14", 1899.00, 12},
                    {1008, "Laptop ASUS TUF", 3299.00, 5},
                    {1012, "Laptop Acer Aspire", 1699.00, 10}
                }, {}},
                Categoria{"Accesorios", {
                    {1103, "Mouse inalambrico", 49.90, 40},
                    {1107, "Teclado mecanico", 189.90, 15},
                    {1110, "Monitor 24 pulgadas", 599.00, 9}
                }, {}}
            }},
            Categoria{"Celulares", {
                {2002, "Samsung Galaxy A15", 799.00, 20},
                {2005, "Xiaomi Redmi 13", 649.00, 25},
                {2009, "Motorola G24", 549.00, 18}
            }, {}},
            Categoria{"Audio", {
                {2101, "Audifonos Bluetooth", 129.90, 30},
                {2104, "Parlante portatil", 159.90, 14}
            }, {}}
        }},
        Categoria{"Hogar", {}, {
            Categoria{"Cocina", {
                {3001, "Licuadora", 189.00, 22},
                {3006, "Olla arrocera", 149.90, 16},
                {3010, "Cafetera", 259.00, 7}
            }, {}},
            Categoria{"Muebles", {
                {3101, "Escritorio", 349.00, 6},
                {3105, "Silla ergonomica", 499.00, 11}
            }, {}}
        }},
        Categoria{"Ropa", {}, {
            Categoria{"Hombre", {
                {4001, "Polo de algodon", 59.90, 50},
                {4004, "Jean clasico", 119.90, 35}
            }, {}},
            Categoria{"Mujer", {
                {4101, "Blusa", 79.90, 28},
                {4105, "Casaca", 189.90, 17},
                {4108, "Vestido", 139.90, 13}
            }, {}}
        }},
        Categoria{"Libros", {
            {5001, "Estructuras de Datos en C++", 119.00, 10},
            {5003, "Calculo Diferencial", 89.90, 12},
            {5007, "Probabilidad y Estadistica", 99.00, 9}
        }, {}}
    }};
}

string aMinuscula(string texto) {
    for (char& c : texto) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return texto;
}

int contarProductos(const Categoria& c) {
    if (c.hijas.empty()) {
        return c.productos.size();
    }
    int total = c.productos.size();
    for (const Categoria& h : c.hijas) {
        total += contarProductos(h);
    }
    return total;
}

int contarCategorias(const Categoria& c) {
    if (c.hijas.empty()) {
        return 1;
    }
    int total = 1;
    for (const Categoria& h : c.hijas) {
        total += contarCategorias(h);
    }
    return total;
}

int altura(const Categoria& c) {
    if (c.hijas.empty()) {
        return 1;
    }
    int mayor = 0;
    for (const Categoria& h : c.hijas) {
        int a = altura(h);
        if (a > mayor) {
            mayor = a;
        }
    }
    return mayor + 1;
}

int stockLista(const vector<Producto>& v, size_t i) {
    if (i == v.size()) {
        return 0;
    }
    return v[i].stock + stockLista(v, i + 1);
}

double valorLista(const vector<Producto>& v, size_t i) {
    if (i == v.size()) {
        return 0.0;
    }
    return v[i].precio * v[i].stock + valorLista(v, i + 1);
}

int stockTotal(const Categoria& c) {
    int total = stockLista(c.productos, 0);
    for (const Categoria& h : c.hijas) {
        total += stockTotal(h);
    }
    return total;
}

double valorTotal(const Categoria& c) {
    double total = valorLista(c.productos, 0);
    for (const Categoria& h : c.hijas) {
        total += valorTotal(h);
    }
    return total;
}

void mostrarArbol(const Categoria& c, int nivel) {
    cout << string(nivel * 3, ' ') << "- " << c.nombre
         << " (" << contarProductos(c) << " productos)" << endl;
    for (const Categoria& h : c.hijas) {
        mostrarArbol(h, nivel + 1);
    }
}

void listarHojas(const Categoria& c) {
    if (c.hijas.empty()) {
        cout << "- " << c.nombre << " (" << c.productos.size() << " productos)" << endl;
        return;
    }
    for (const Categoria& h : c.hijas) {
        listarHojas(h);
    }
}

const Categoria* buscarCategoria(const Categoria& c, const string& nombre) {
    if (aMinuscula(c.nombre) == aMinuscula(nombre)) {
        return &c;
    }
    for (const Categoria& h : c.hijas) {
        const Categoria* r = buscarCategoria(h, nombre);
        if (r != nullptr) {
            return r;
        }
    }
    return nullptr;
}

bool buscarRuta(const Categoria& c, const string& nombre, vector<string>& camino) {
    camino.push_back(c.nombre);
    if (aMinuscula(c.nombre) == aMinuscula(nombre)) {
        return true;
    }
    for (const Categoria& h : c.hijas) {
        if (buscarRuta(h, nombre, camino)) {
            return true;
        }
    }
    camino.pop_back();
    return false;
}

int busquedaBinaria(const vector<Producto>& v, int codigo, int inicio, int fin) {
    if (inicio > fin) {
        return -1;
    }
    int medio = (inicio + fin) / 2;
    if (v[medio].codigo == codigo) {
        return medio;
    }
    if (codigo < v[medio].codigo) {
        return busquedaBinaria(v, codigo, inicio, medio - 1);
    }
    return busquedaBinaria(v, codigo, medio + 1, fin);
}

const Producto* buscarProducto(const Categoria& c, int codigo, string& donde) {
    int pos = busquedaBinaria(c.productos, codigo, 0, static_cast<int>(c.productos.size()) - 1);
    if (pos != -1) {
        donde = c.nombre;
        return &c.productos[pos];
    }
    for (const Categoria& h : c.hijas) {
        const Producto* p = buscarProducto(h, codigo, donde);
        if (p != nullptr) {
            return p;
        }
    }
    return nullptr;
}

int rastro(const Categoria& c, int nivel) {
    string sangria(nivel * 3, ' ');
    cout << sangria << "ida: contarProductos(" << c.nombre << ")" << endl;
    int total = c.productos.size();
    for (const Categoria& h : c.hijas) {
        total += rastro(h, nivel + 1);
    }
    cout << sangria << "vuelta: " << c.nombre << " = " << total << endl;
    return total;
}

string leerTexto(const string& mensaje) {
    cout << mensaje;
    string linea;
    if (!getline(cin, linea)) {
        exit(0);
    }
    return linea;
}

int leerEntero(const string& mensaje) {
    while (true) {
        string linea = leerTexto(mensaje);
        try {
            size_t pos = 0;
            int valor = stoi(linea, &pos);
            if (pos == linea.size()) {
                return valor;
            }
        } catch (...) {
        }
        cout << "Entrada invalida, intente de nuevo." << endl;
    }
}

void mostrarMenu() {
    cout << endl;
    cout << "GESTION DE CATEGORIAS DE PRODUCTOS" << endl;
    cout << "1. Mostrar arbol de categorias" << endl;
    cout << "2. Resumen de una categoria" << endl;
    cout << "3. Ruta de una categoria" << endl;
    cout << "4. Listar categorias hoja" << endl;
    cout << "5. Buscar producto por codigo" << endl;
    cout << "6. Rastro de llamadas recursivas" << endl;
    cout << "0. Salir" << endl;
}

void resumenCategoria(const Categoria& raiz) {
    string nombre = leerTexto("Nombre de la categoria: ");
    const Categoria* c = buscarCategoria(raiz, nombre);
    if (c == nullptr) {
        cout << "La categoria no existe." << endl;
        return;
    }
    cout << "Categoria: " << c->nombre << endl;
    cout << "Productos en total: " << contarProductos(*c) << endl;
    cout << "Categorias incluidas: " << contarCategorias(*c) << endl;
    cout << "Niveles de profundidad: " << altura(*c) << endl;
    cout << "Unidades en stock: " << stockTotal(*c) << endl;
    cout << fixed << setprecision(2);
    cout << "Valor del inventario: S/ " << valorTotal(*c) << endl;
}

void rutaCategoria(const Categoria& raiz) {
    string nombre = leerTexto("Nombre de la categoria: ");
    vector<string> camino;
    if (!buscarRuta(raiz, nombre, camino)) {
        cout << "La categoria no existe." << endl;
        return;
    }
    for (size_t i = 0; i < camino.size(); i++) {
        if (i > 0) {
            cout << " > ";
        }
        cout << camino[i];
    }
    cout << endl;
}

void buscarPorCodigo(const Categoria& raiz) {
    int codigo = leerEntero("Codigo del producto: ");
    string donde;
    const Producto* p = buscarProducto(raiz, codigo, donde);
    if (p == nullptr) {
        cout << "No existe un producto con ese codigo." << endl;
        return;
    }
    cout << fixed << setprecision(2);
    cout << p->codigo << " | " << p->nombre << " | S/ " << p->precio
         << " | stock " << p->stock << " | categoria " << donde << endl;
}

void rastroCategoria(const Categoria& raiz) {
    string nombre = leerTexto("Nombre de la categoria: ");
    const Categoria* c = buscarCategoria(raiz, nombre);
    if (c == nullptr) {
        cout << "La categoria no existe." << endl;
        return;
    }
    rastro(*c, 0);
}

int main() {
    const Categoria tienda = crearCatalogo();
    int opcion = -1;
    while (opcion != 0) {
        mostrarMenu();
        opcion = leerEntero("Opcion: ");
        cout << endl;
        switch (opcion) {
            case 1:
                mostrarArbol(tienda, 0);
                break;
            case 2:
                resumenCategoria(tienda);
                break;
            case 3:
                rutaCategoria(tienda);
                break;
            case 4:
                listarHojas(tienda);
                break;
            case 5:
                buscarPorCodigo(tienda);
                break;
            case 6:
                rastroCategoria(tienda);
                break;
            case 0:
                cout << "Fin del programa." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
        }
    }
    return 0;
}
