#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// Comparadores. comp(a, b) es true si "a" debe quedar ARRIBA de "b" en el heap.
// Solo usan operator< para que T no tenga que definir mas operadores.
template <typename T>
struct Mayor {          // MaxHeap: arriba el mas grande
    bool operator()(const T &a, const T &b) const { return b < a; }
};

template <typename T>
struct Menor {          // MinHeap: arriba el mas chico
    bool operator()(const T &a, const T &b) const { return a < b; }
};

// Heap binario guardado en un arreglo (vector).
// Para el nodo i: padre = (i - 1) / 2, hijo izq = 2i + 1, hijo der = 2i + 2
// Con Comp = Mayor<T> funciona como MaxHeap y con Comp = Menor<T> como MinHeap.
template <typename T, typename Comp>
class Heap {
private:
    vector<T> data;
    Comp comp;
    long long comparaciones;

    bool compara(const T &a, const T &b);
    void intercambia(int a, int b);
    void subir(int i);     // sift-up
    void bajar(int i);     // sift-down

public:
    Heap() : comparaciones(0) {}
    Heap(Comp c) : comp(c), comparaciones(0) {}

    void push(T value);
    void pop();
    T top();
    int size() { return data.size(); }
    bool empty() { return data.empty(); }
    int height();

    long long getComparaciones() { return comparaciones; }
    void reiniciaComparaciones() { comparaciones = 0; }
    void clear() { data.clear(); }
    void print();
};

// Todas las comparaciones pasan por aqui para poder contarlas
template <typename T, typename Comp>
bool Heap<T, Comp>::compara(const T &a, const T &b) {
    comparaciones++;
    return comp(a, b);
}

template <typename T, typename Comp>
void Heap<T, Comp>::intercambia(int a, int b) {
    T temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

// Sube el nodo i mientras tenga mas prioridad que su padre
template <typename T, typename Comp>
void Heap<T, Comp>::subir(int i) {
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (!compara(data[i], data[padre])) {
            break;
        }
        intercambia(i, padre);
        i = padre;
    }
}

// Baja el nodo i mientras algun hijo tenga mas prioridad que el
template <typename T, typename Comp>
void Heap<T, Comp>::bajar(int i) {
    int n = data.size();
    while (true) {
        int izq = 2 * i + 1;
        int der = 2 * i + 2;
        int elegido = i;
        if (izq < n && compara(data[izq], data[elegido])) elegido = izq;
        if (der < n && compara(data[der], data[elegido])) elegido = der;
        if (elegido == i) {
            break;
        }
        intercambia(i, elegido);
        i = elegido;
    }
}

// Agrega al final y lo sube. O(log n)
template <typename T, typename Comp>
void Heap<T, Comp>::push(T value) {
    data.push_back(value);
    subir(data.size() - 1);
}

// Quita la raiz: pone el ultimo en la raiz y lo baja. O(log n)
template <typename T, typename Comp>
void Heap<T, Comp>::pop() {
    if (data.empty()) {
        throw out_of_range("el heap esta vacio");
    }
    data[0] = data.back();
    data.pop_back();
    if (!data.empty()) {
        bajar(0);
    }
}

// Regresa la raiz sin quitarla. O(1)
template <typename T, typename Comp>
T Heap<T, Comp>::top() {
    if (data.empty()) {
        throw out_of_range("el heap esta vacio");
    }
    return data[0];
}

// Numero de niveles del arbol. Como el heap es un arbol completo
// la altura es floor(log2 n) + 1 (0 si esta vacio).
template <typename T, typename Comp>
int Heap<T, Comp>::height() {
    int niveles = 0;
    int n = data.size();
    while (n > 0) {
        niveles++;
        n = n / 2;
    }
    return niveles;
}

template <typename T, typename Comp>
void Heap<T, Comp>::print() {
    cout << "[ ";
    for (int i = 0; i < (int)data.size(); i++) {
        cout << data[i] << " ";
    }
    cout << "]  (size = " << data.size() << ", altura = " << height() << ")" << endl;
}

#endif
