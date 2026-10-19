#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <cmath>
#include "Registro.h"
#include "Queue.h"
#include "Stack.h"
#include "DoublyLinkedList.h"
using namespace std;

// Datos que usan todas las opciones del menu
DoublyLinkedList<Registro> registros;
string nombreArchivo;
bool ordenado = false;

// Ultimo dia buscado en la opcion 2 (lo usa la opcion 3)
bool hayBusqueda = false;
int diaBuscado = 0;       // AAAAMMDD
string textoDia;          // "Sep 14 2024"

// Lee el archivo, mete cada linea a una Fila y luego la procesa
bool cargarArchivo() {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    Queue<string> fila;
    string linea;
    while (getline(archivo, linea)) {
        fila.enqueue(linea);
    }
    archivo.close();
    cout << endl << "Lineas leidas: " << fila.size() << endl;

    int numLinea = 0;
    int cargados = 0;
    int omitidos = 0;
    while (!fila.isEmpty()) {
        linea = fila.dequeue();
        numLinea++;

        Registro r;
        string motivo;
        if (leerRegistro(linea, r, motivo)) {
            registros.addLast(r);
            cargados++;
        } else {
            cout << "  Linea " << numLinea << " omitida: " << motivo << endl;
            omitidos++;
        }
    }

    cout << "Registros cargados: " << cargados << endl;
    cout << "Lineas omitidas:    " << omitidos << endl;
    return true;
}

// Escribe la lista en out/output608.out con el formato original
void guardarSalida() {
    // binary para que en Windows los saltos de linea queden igual que el original
    ofstream salida("out/output608.out", ios::binary);
    NodeD<Registro>* aux = registros.getHead();
    while (aux != nullptr) {
        salida << aux->data << "\n";
        aux = aux->next;
    }
    salida.close();
}

void opcionOrdenar() {
    if (ordenado || registros.estaOrdenada()) {
        ordenado = true;
        cout << endl << "La lista ya esta ordenada, no se ordena de nuevo." << endl;
        return;
    }

    cout << endl << "Prediccion: el numero de comparaciones va a crecer como..." << endl;
    cout << "  1) n log n" << endl;
    cout << "  2) n^2" << endl;
    cout << "Opcion: ";
    string prediccion;
    getline(cin, prediccion);
    if (prediccion == "1") {
        prediccion = "n log n";
    } else {
        prediccion = "n^2";
    }

    auto inicio = chrono::high_resolution_clock::now();
    registros.mergeSort();
    auto fin = chrono::high_resolution_clock::now();
    double tiempo = chrono::duration<double>(fin - inicio).count() * 1000;
    ordenado = true;

    // Merge Sort nunca hace mas de n*log2(n) comparaciones
    int n = registros.getSize();
    double nLogN = n * log2(n);
    string real;
    if (registros.comparaciones <= nLogN) {
        real = "n log n";
    } else {
        real = "n^2";
    }

    cout << endl << "-------------------------------------------" << endl;
    cout << "Algoritmo:           Merge Sort" << endl;
    cout << "Archivo:             " << nombreArchivo << endl;
    cout << "Tamano de datos:     " << n << " registros" << endl;
    cout << "Tiempo:              " << tiempo << " ms" << endl;
    cout << "Comparaciones:       " << registros.comparaciones << endl;
    cout << "n log2 n:            " << (long long)nLogN << endl;
    cout << "n^2:                 " << (long long)n * n << endl;
    cout << "Profundidad maxima:  " << registros.profundidadMax << endl;
    cout << "Prediccion:          " << prediccion << endl;
    cout << "Resultado real:      " << real << endl;
    if (prediccion == real) {
        cout << "Comparacion:         SI coincidio con la prediccion" << endl;
    } else {
        cout << "Comparacion:         NO coincidio con la prediccion" << endl;
    }
    cout << "-------------------------------------------" << endl;

    guardarSalida();
    cout << "Datos ordenados guardados en out/output608.out" << endl;
}

// Pide un dia como "Sep 14 2024". Si es valido lo guarda en diaBuscado y textoDia.
bool pedirDia() {
    cout << "Dia a buscar (ejemplo: Sep 14 2024): ";
    string linea;
    getline(cin, linea);

    stringstream ss(linea);
    string mes, dia, anio;
    ss >> mes >> dia >> anio;
    if (ss.fail()) {
        cout << "ERROR: formato invalido, se espera: Mes Dia Anio" << endl;
        return false;
    }

    string motivo;
    if (!fechaValida(mes, dia, anio, motivo)) {
        cout << "ERROR: " << motivo << endl;
        return false;
    }

    diaBuscado = stoi(anio) * 10000 + mesANumero(mes) * 100 + stoi(dia);
    textoDia = linea;
    return true;
}

void opcionBuscarDia() {
    if (!ordenado) {
        cout << endl << "La lista no esta ordenada. Primero usa la opcion 1." << endl;
        return;
    }
    cout << endl;
    if (!pedirDia()) {
        return;
    }
    hayBusqueda = true;

    // como la lista esta ordenada, saltamos los dias anteriores...
    NodeD<Registro>* aux = registros.getHead();
    while (aux != nullptr && llaveDia(aux->data) < diaBuscado) {
        aux = aux->next;
    }

    // ...mostramos los del dia y paramos en cuanto pasamos de ese dia
    int total = 0;
    cout << endl;
    while (aux != nullptr && llaveDia(aux->data) == diaBuscado) {
        cout << "   " << aux->data << endl;
        total++;
        aux = aux->next;
    }

    if (total == 0) {
        cout << "No hay registros para el dia " << textoDia << endl;
    } else {
        cout << endl << "Total de registros el " << textoDia << ": " << total << endl;
    }
}

// TODO: Mostrar logs por dia en orden descendente
//  1. Si no esta ordenado, avisar (igual que en la opcion 2).
//  2. Si hayBusqueda es false, llamar a pedirDia().
//  3. Recorrer la lista como en la opcion 2 y hacer push de cada registro del dia a un Stack<Registro>.
//  4. Hacer pop hasta que la pila quede vacia, imprimiendo cada registro.
void opcionDescendente() {
    cout << endl << "Opcion pendiente." << endl;
}

// TODO: Estadisticas del archivo
//  - Total de registros (registros.getSize()).
//  - Dia con mas incidentes, tipo de evento mas frecuente e IP que mas aparece,
//    cada uno con su numero de apariciones.
//  - Si hay empate, mostrar todos los empatados.
void opcionEstadisticas() {
    cout << endl << "Opcion pendiente." << endl;
}

int main() {
    cout << "===== EVIDENCIA 2 - ANALIZADOR DE LOGS =====" << endl;
    cout << "Elige el archivo a cargar:" << endl;
    cout << "  1) data/log607-2.txt" << endl;
    cout << "  2) data/log607-1.txt" << endl;
    cout << "  3) data/log_invalidos.txt  (prueba de validacion)" << endl;
    cout << "Opcion: ";
    string opcion;
    getline(cin, opcion);

    if (opcion == "1") {
        nombreArchivo = "data/log607-2.txt";
    } else if (opcion == "2") {
        nombreArchivo = "data/log607-1.txt";
    } else if (opcion == "3") {
        nombreArchivo = "data/log_invalidos.txt";
    } else {
        cout << "Opcion invalida." << endl;
        return 1;
    }

    if (!cargarArchivo()) {
        cout << "ERROR: no se pudo abrir " << nombreArchivo << endl;
        cout << "Ejecuta el programa desde la carpeta Evidence2." << endl;
        return 1;
    }

    while (true) {
        cout << endl;
        cout << "================ MENU ================" << endl;
        cout << "  1) Ordenar por fecha y hora" << endl;
        cout << "  2) Buscar logs por dia" << endl;
        cout << "  3) Mostrar logs por dia en orden descendente" << endl;
        cout << "  4) Estadisticas del archivo" << endl;
        cout << "  0) Salir" << endl;
        cout << "Opcion: ";

        if (!getline(cin, opcion)) {
            break;
        }

        if (opcion == "0") {
            cout << "Adios." << endl;
            break;
        } else if (opcion == "1") {
            opcionOrdenar();
        } else if (opcion == "2") {
            opcionBuscarDia();
        } else if (opcion == "3") {
            opcionDescendente();
        } else if (opcion == "4") {
            opcionEstadisticas();
        } else {
            cout << "Opcion invalida." << endl;
        }
    }

    return 0;
}
