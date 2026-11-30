#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Heap.h"
#include "HeapSort.h"
#include "BST.h"
#include "IP.h"
using namespace std;

void titulo(string texto) {
    cout << endl << "==================================================" << endl;
    cout << texto << endl;
    cout << "==================================================" << endl;
}

void caso(string texto) {
    cout << endl << "--- " << texto << " ---" << endl;
}

string siNo(bool valor) {
    return valor ? "si" : "no";
}

void imprime(vector<int> v) {
    cout << "[ ";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i] << " ";
    }
    cout << "]" << endl;
}

void pruebaMaxHeap() {
    titulo("MAX HEAP (Heap<int, Mayor<int>>)");
    Heap<int, Mayor<int> > heap;

    caso("Caso 1: heap vacio");
    cout << "Vacio: " << siNo(heap.empty()) << "  Tamano: " << heap.size()
         << "  Altura: " << heap.height() << endl;
    try {
        heap.top();
    } catch (out_of_range &e) {
        cout << "top() -> ERROR controlado: " << e.what() << endl;
    }
    try {
        heap.pop();
    } catch (out_of_range &e) {
        cout << "pop() -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 2: un solo elemento");
    heap.push(7);
    cout << "push(7) -> ";
    heap.print();
    cout << "top() -> " << heap.top() << endl;
    heap.pop();
    cout << "pop()   -> ";
    heap.print();

    caso("Caso 3: varios elementos (con repetidos)");
    int datos[] = {5, 12, 3, 20, 8, 12, 1, 15};
    for (int i = 0; i < 8; i++) {
        heap.push(datos[i]);
        cout << "push(" << datos[i] << ") -> ";
        heap.print();
    }
    cout << "Comparaciones hasta ahora: " << heap.getComparaciones() << endl;
    cout << "Extraer todo: ";
    while (!heap.empty()) {
        cout << heap.top() << " ";
        heap.pop();
    }
    cout << endl;
}

void pruebaMinHeap() {
    titulo("MIN HEAP (Heap<int, Menor<int>>)");
    Heap<int, Menor<int> > heap;
    int datos[] = {5, 12, 3, 20, 8, 12, 1, 15};
    for (int i = 0; i < 8; i++) {
        heap.push(datos[i]);
    }
    cout << "Despues de 8 push -> ";
    heap.print();
    cout << "top() -> " << heap.top() << endl;
    cout << "Extraer todo: ";
    while (!heap.empty()) {
        cout << heap.top() << " ";
        heap.pop();
    }
    cout << endl;
}

void pruebaAltura() {
    titulo("ALTURA DEL HEAP = floor(log2 n) + 1");
    Heap<int, Mayor<int> > heap;
    int marcas[] = {1, 2, 3, 4, 7, 8, 15, 16, 1000};
    int m = 0;
    for (int i = 1; i <= 1000; i++) {
        heap.push(i);
        if (i == marcas[m]) {
            cout << "n = " << i << "  ->  altura " << heap.height() << endl;
            m++;
        }
    }
}

void pruebaHeapSort() {
    titulo("HEAP SORT");
    vector<int> datos = {9, 4, 7, 1, 8, 2, 2, 10, 0, 5};
    int altura;

    caso("Caso 1: vector desordenado");
    cout << "Original:            ";
    imprime(datos);

    Heap<int, Mayor<int> > maxHeap;
    vector<int> desc = heapSort(datos, maxHeap, altura);
    cout << "Con MaxHeap (desc):  ";
    imprime(desc);
    cout << "Altura lleno: " << altura << "  Comparaciones: " << maxHeap.getComparaciones() << endl;

    Heap<int, Menor<int> > minHeap;
    vector<int> asc = heapSort(datos, minHeap, altura);
    cout << "Con MinHeap (asc):   ";
    imprime(asc);
    cout << "Altura lleno: " << altura << "  Comparaciones: " << minHeap.getComparaciones() << endl;

    caso("Caso 2: vector vacio");
    vector<int> vacio;
    imprime(heapSort(vacio, minHeap, altura));
    cout << "Altura lleno: " << altura << endl;

    caso("Caso 3: comparaciones al duplicar n (orden aleatorio)");
    unsigned int semilla = 12345;
    long long anterior = 0;
    for (int n = 1000; n <= 16000; n *= 2) {
        vector<int> v;
        for (int i = 0; i < n; i++) {
            semilla = semilla * 1103515245 + 12345;
            v.push_back((semilla / 65536) % 100000);
        }
        heapSort(v, maxHeap, altura);
        long long c = maxHeap.getComparaciones();
        cout << "n = " << n << "\tcomparaciones = " << c;
        if (anterior > 0) {
            cout << "\tcrecio x" << (double)c / anterior;
        }
        cout << endl;
        anterior = c;
    }
    cout << "Crece un poco mas del doble -> O(n log n)" << endl;
}

IP ip(string texto) {
    IP r;
    string motivo;
    leerIP(texto, r, motivo);
    return r;
}

void pruebaIP() {
    titulo("VALIDACION Y CONVERSION DE IP");
    string pruebas[] = {"10.14.1.5", "0.0.0.0", "255.255.255.255", "10.14.300.1",
                        "10.14.1", "10.14.1.1.1", "10..1.1", "a.b.c.d", "", "1.2.3.4 "};
    for (int i = 0; i < 10; i++) {
        IP r;
        string motivo;
        bool ok = leerIP(pruebas[i], r, motivo);
        cout << "\"" << pruebas[i] << "\" -> ";
        if (ok) {
            cout << "valida, numero = " << r.valor << endl;
        } else {
            cout << motivo << endl;
        }
    }
    cout << "Comparacion numerica: 10.14.9.1 < 10.14.10.1 ? "
         << siNo(ip("10.14.9.1") < ip("10.14.10.1")) << "  (como texto seria no)" << endl;
}

void pruebaBST() {
    titulo("BST DE IPs CON CONTADOR");
    BST<IP> arbol;
    int comp;

    caso("Caso 1: arbol vacio");
    cout << "Vacio: " << siNo(arbol.empty()) << "  Nodos: " << arbol.size()
         << "  Altura: " << arbol.height() << endl;
    cout << "search(10.14.1.1) -> " << arbol.search(ip("10.14.1.1"), comp)
         << " (comparaciones: " << comp << ")" << endl;

    caso("Caso 2: insertar con repetidos");
    string ips[] = {"10.14.50.1", "10.14.9.1", "10.14.100.1", "10.14.9.1",
                    "192.168.1.1", "10.14.50.1", "10.14.9.1", "1.1.1.1"};
    for (int i = 0; i < 8; i++) {
        arbol.insert(ip(ips[i]));
        cout << "insert(" << ips[i] << ")  nodos = " << arbol.size()
             << "  altura = " << arbol.height() << endl;
    }

    caso("Caso 3: recorrido inorden (IP menor a mayor numericamente)");
    vector<Conteo<IP> > lista = arbol.inorden();
    for (int i = 0; i < (int)lista.size(); i++) {
        cout << "   " << lista[i].llave << "  x" << lista[i].total << endl;
    }

    caso("Caso 4: search");
    string buscar[] = {"10.14.9.1", "10.14.50.1", "1.1.1.1", "8.8.8.8"};
    for (int i = 0; i < 4; i++) {
        int veces = arbol.search(ip(buscar[i]), comp);
        cout << "search(" << buscar[i] << ") -> " << veces
             << " apariciones, " << comp << " comparaciones" << endl;
    }

    caso("Caso 5: insertar en orden creciente (peor caso: se vuelve lista)");
    BST<IP> lineal;
    for (int i = 1; i <= 10; i++) {
        lineal.insert(ip("10.0.0." + to_string(i)));
    }
    cout << "Nodos: " << lineal.size() << "  Altura: " << lineal.height() << endl;
}

int main() {
    pruebaMaxHeap();
    pruebaMinHeap();
    pruebaAltura();
    pruebaHeapSort();
    pruebaIP();
    pruebaBST();
    cout << endl << "Fin de las pruebas." << endl;
    return 0;
}
