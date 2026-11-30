#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include "Registro.h"
#include "LectorJSON.h"
#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"
#include "IP.h"
using namespace std;

// Datos que usan todas las opciones del menu
vector<Registro> registros;
BST<IP> arbolIPs;           // se construye una sola vez al leer el archivo
string nombreArchivo;

// ----------------------------------------------------------------------
// Lectura y validacion
// ----------------------------------------------------------------------

bool cargarArchivo() {
    vector<ObjetoJSON> objetos;
    LectorJSON lector;
    string error;
    if (!lector.leer(nombreArchivo, objetos, error)) {
        cout << "ERROR: " << error << endl;
        return false;
    }
    if (error != "") {
        cout << "AVISO: " << error << endl;
    }

    int invalidos = 0;
    cout << endl;
    for (int i = 0; i < (int)objetos.size(); i++) {
        Registro r;
        string motivo;
        if (leerRegistro(objetos[i], r, motivo)) {
            registros.push_back(r);
            arbolIPs.insert(r.ip);
        } else {
            if (invalidos == 0) {
                cout << "Registros invalidos:" << endl;
            }
            cout << "  Registro " << objetos[i].posicion << " (linea " << objetos[i].linea
                 << "): " << motivo << endl;
            invalidos++;
        }
    }

    cout << endl << "-------------------------------------------" << endl;
    cout << "Archivo:              " << nombreArchivo << endl;
    cout << "Registros leidos:     " << objetos.size() << endl;
    cout << "Registros validos:    " << registros.size() << endl;
    cout << "Registros invalidos:  " << invalidos << endl;
    cout << "IPs distintas (BST):  " << arbolIPs.size() << endl;
    cout << "-------------------------------------------" << endl;
    return true;
}

// ----------------------------------------------------------------------
// Utilidades de entrada
// ----------------------------------------------------------------------

// Lee un numero entre min y max. Repite hasta que sea valido.
// Regresa -1 si se acabo la entrada (Ctrl+Z / Ctrl+D).
int leerOpcion(string mensaje, int min, int max) {
    while (true) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            return -1;
        }
        linea = recorta(linea);
        if (linea.size() > 0 && linea[linea.size() - 1] == '\r') {
            linea = recorta(linea.substr(0, linea.size() - 1));
        }
        if (!esNumero(linea) || linea.size() > 6) {
            cout << "  Escribe un numero del " << min << " al " << max << "." << endl;
            continue;
        }
        int valor = stoi(linea);
        if (valor < min || valor > max) {
            cout << "  Opcion fuera de rango (" << min << " a " << max << ")." << endl;
            continue;
        }
        return valor;
    }
}

// ----------------------------------------------------------------------
// Opciones 1 y 2: ordenar con Heap Sort
// ----------------------------------------------------------------------

string PREDICCIONES[5] = {"", "aprox. igual", "aprox. el doble",
                          "un poco mas del doble", "aprox. cuatro veces"};

// Clasifica cuanto crecieron las comparaciones al duplicar n
int clasificaCrecimiento(double factor) {
    if (factor < 1.5) return 1;     // O(1) / O(log n)
    if (factor < 2.05) return 2;    // O(n)
    if (factor < 3.0) return 3;     // O(n log n)
    return 4;                       // O(n^2)
}

bool guardarSalida(const vector<Registro> &datos, string archivo) {
    // binary para que en Windows los saltos de linea queden como "\n"
    ofstream salida(archivo, ios::binary);
    if (!salida.is_open()) {
        return false;
    }
    for (int i = 0; i < (int)datos.size(); i++) {
        salida << datos[i] << "\n";
    }
    salida.close();
    return true;
}

// Comp = Mayor<Registro> (MaxHeap, mayor a menor) o Menor<Registro> (MinHeap, menor a mayor)
template <typename Comp>
void opcionOrdenar(string tipoHeap, string sentido, string archivoSalida) {
    if (registros.empty()) {
        cout << endl << "No hay registros validos para ordenar." << endl;
        return;
    }

    cout << endl << "Prediccion: si el archivo tuviera el DOBLE de registros," << endl;
    cout << "el numero de comparaciones seria..." << endl;
    for (int i = 1; i <= 4; i++) {
        cout << "  " << i << ") " << PREDICCIONES[i] << endl;
    }
    int prediccion = leerOpcion("Opcion: ", 1, 4);
    if (prediccion == -1) return;

    // Ordenamiento con todos los registros
    Heap<Registro, Comp> heap;
    int altura;
    auto inicio = chrono::high_resolution_clock::now();
    vector<Registro> ordenados = heapSort(registros, heap, altura);
    auto fin = chrono::high_resolution_clock::now();
    double tiempo = chrono::duration<double>(fin - inicio).count() * 1000;
    long long comparaciones = heap.getComparaciones();

    // Para revisar la prediccion se ordena tambien la mitad de los registros:
    // pasar de n/2 a n es lo mismo que duplicar el archivo.
    int n = registros.size();
    vector<Registro> mitad(registros.begin(), registros.begin() + n / 2);
    Heap<Registro, Comp> heapMitad;
    int alturaMitad;
    heapSort(mitad, heapMitad, alturaMitad);
    long long compMitad = heapMitad.getComparaciones();
    double factor = compMitad > 0 ? (double)comparaciones / compMitad : 0;
    int real = clasificaCrecimiento(factor);

    bool guardado = guardarSalida(ordenados, archivoSalida);

    cout << endl << "-------------------------------------------" << endl;
    cout << "Algoritmo:            Heap Sort con " << tipoHeap << endl;
    cout << "Orden:                " << sentido << endl;
    cout << "Registros:            " << n << endl;
    cout << "Tiempo:               " << tiempo << " ms" << endl;
    cout << "Comparaciones:        " << comparaciones << endl;
    cout << "n log2 n:             " << (long long)(n * log2(n)) << endl;
    cout << "Altura del heap:      " << altura << " niveles (con los " << n << " registros)" << endl;
    cout << endl;
    cout << "Comparaciones n/2:    " << compMitad << " (" << n / 2 << " registros)" << endl;
    cout << "Al duplicar crecio:   x" << factor << " -> " << PREDICCIONES[real] << endl;
    cout << "Tu prediccion:        " << PREDICCIONES[prediccion] << endl;
    if (prediccion == real) {
        cout << "Resultado:            SI coincidio con la prediccion" << endl;
    } else {
        cout << "Resultado:            NO coincidio con la prediccion" << endl;
    }
    cout << "(Heap Sort es O(n log n): al duplicar n crece un poco mas del doble)" << endl;
    cout << "-------------------------------------------" << endl;
    if (guardado) {
        cout << "Registros ordenados guardados en " << archivoSalida << endl;
    } else {
        cout << "ERROR: no se pudo escribir " << archivoSalida
             << " (revisa que exista la carpeta out/)" << endl;
    }
}

// ----------------------------------------------------------------------
// Opcion 3: top 10 de IPs
// ----------------------------------------------------------------------

// Comparador para el MaxHeap de (IP, registros):
// arriba la IP con mas registros; si empatan, arriba la IP menor (numericamente)
struct PorRegistros {
    bool operator()(const Conteo<IP> &a, const Conteo<IP> &b) const {
        if (a.total != b.total) return a.total > b.total;
        return a.llave < b.llave;
    }
};

void opcionTop10() {
    if (arbolIPs.empty()) {
        cout << endl << "No hay IPs registradas." << endl;
        return;
    }

    // El BST ya tiene el conteo: se recorre inorden y cada par va al MaxHeap
    vector<Conteo<IP> > conteos = arbolIPs.inorden();
    Heap<Conteo<IP>, PorRegistros> heap;
    for (int i = 0; i < (int)conteos.size(); i++) {
        heap.push(conteos[i]);
    }

    cout << endl << "-------------------------------------------" << endl;
    cout << "Top 10 de IPs con mas registros" << endl << endl;
    cout << "Lugar   IP                 Registros" << endl;
    int lugar = 0;
    int ultimoTotal = 0;
    while (!heap.empty() && lugar < 10) {
        Conteo<IP> c = heap.top();
        heap.pop();
        lugar++;
        ultimoTotal = c.total;

        string ip = c.llave.texto;
        cout << "  " << lugar << (lugar < 10 ? "     " : "    ") << ip;
        for (int i = ip.size(); i < 19; i++) cout << " ";
        cout << c.total << endl;
    }

    // Empate en el lugar 10: se cuentan las que siguen con el mismo numero
    int empatadas = 0;
    while (!heap.empty() && heap.top().total == ultimoTotal) {
        heap.pop();
        empatadas++;
    }
    cout << endl;
    if (empatadas == 1) {
        cout << "Hay 1 IP mas con " << ultimoTotal << " registros fuera del top 10" << endl;
    } else if (empatadas > 1) {
        cout << "Hay " << empatadas << " IPs mas con " << ultimoTotal
             << " registros fuera del top 10" << endl;
    } else {
        cout << "No hay empates en el lugar " << lugar << "." << endl;
    }
    cout << "(Empates dentro del top: va primero la IP menor)" << endl;
    cout << "IPs distintas: " << arbolIPs.size() << endl;
    cout << "-------------------------------------------" << endl;
}

// ----------------------------------------------------------------------
// Opcion 4: buscar una IP en el BST
// ----------------------------------------------------------------------

void opcionBuscarIP() {
    IP ip;
    while (true) {
        cout << endl << "IP a buscar (ejemplo: 10.14.14.131, Enter para regresar): ";
        string texto;
        if (!getline(cin, texto)) return;
        texto = recorta(texto);
        if (texto == "") return;

        string motivo;
        if (leerIP(texto, ip, motivo)) break;
        cout << "ERROR: " << motivo << " (deben ser 4 numeros de 0 a 255 separados por punto)" << endl;
    }

    int comparaciones;
    int veces = arbolIPs.search(ip, comparaciones);
    int n = arbolIPs.size();
    int altura = arbolIPs.height();
    int logN = n > 0 ? (int)ceil(log2(n)) : 0;

    cout << endl << "-------------------------------------------" << endl;
    if (veces > 0) {
        cout << "La IP " << ip.texto << " aparece " << veces
             << (veces == 1 ? " vez" : " veces") << " en el archivo." << endl;
    } else {
        cout << "No hay registros para la IP " << ip.texto << "." << endl;
    }
    cout << endl;
    cout << "Comparaciones de la busqueda: " << comparaciones << endl;
    cout << "Altura actual del BST:        " << altura << " niveles" << endl;
    cout << "IPs distintas (n):            " << n << endl;
    cout << "ceil(log2 n):                 " << logN << "  (altura de un arbol balanceado)" << endl;
    if (logN > 0) {
        cout << "Altura / ceil(log2 n):        " << (double)altura / logN << endl;
    }
    cout << "(La busqueda nunca hace mas comparaciones que la altura del arbol)" << endl;
    cout << "-------------------------------------------" << endl;
}

// ----------------------------------------------------------------------
// Menu
// ----------------------------------------------------------------------

int main() {
    cout << "===== EVIDENCIA 3 - ANALIZADOR DE LOGS (HEAP Y BST) =====" << endl;
    cout << "Elige el archivo a cargar:" << endl;
    cout << "  1) data/log608-3.json" << endl;
    cout << "  2) data/log_invalidos.json  (prueba de validacion)" << endl;
    int archivo = leerOpcion("Opcion: ", 1, 2);
    if (archivo == -1) return 0;
    nombreArchivo = (archivo == 1) ? "data/log608-3.json" : "data/log_invalidos.json";

    if (!cargarArchivo()) {
        cout << "Ejecuta el programa desde la carpeta Evidence3." << endl;
        return 1;
    }

    while (true) {
        cout << endl;
        cout << "================ MENU ================" << endl;
        cout << "  1) Ordenar de mayor a menor (MaxHeap)" << endl;
        cout << "  2) Ordenar de menor a mayor (MinHeap)" << endl;
        cout << "  3) Top 10 de IPs con mas registros" << endl;
        cout << "  4) Buscar una IP (BST)" << endl;
        cout << "  5) Salir" << endl;
        int opcion = leerOpcion("Opcion: ", 1, 5);

        if (opcion == -1 || opcion == 5) {
            cout << "Adios." << endl;
            break;
        }

        // Si algo falla dentro de una opcion se avisa y se regresa al menu
        try {
            if (opcion == 1) {
                opcionOrdenar<Mayor<Registro> >("MaxHeap", "mayor a menor (mas reciente primero)",
                                                 "out/output608-1.out");
            } else if (opcion == 2) {
                opcionOrdenar<Menor<Registro> >("MinHeap", "menor a mayor (mas antiguo primero)",
                                                 "out/output608-2.out");
            } else if (opcion == 3) {
                opcionTop10();
            } else if (opcion == 4) {
                opcionBuscarIP();
            }
        } catch (exception &e) {
            cout << endl << "ERROR inesperado: " << e.what() << endl;
            cout << "Se regresa al menu." << endl;
        }
    }

    return 0;
}
