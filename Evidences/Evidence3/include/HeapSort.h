#ifndef HEAPSORT_H
#define HEAPSORT_H

#include <vector>
#include "Heap.h"
using namespace std;

// Heap Sort usando el Heap propio:
//   1) se insertan todos los datos (n push)
//   2) se sacan uno por uno de la raiz (n pop)
// Con un MaxHeap quedan de mayor a menor y con un MinHeap de menor a mayor.
// Recibe el heap por referencia para que despues se puedan leer las
// comparaciones; alturaLlena guarda la altura con todos los datos adentro.
// Complejidad: O(n log n)
template <typename T, typename Comp>
vector<T> heapSort(const vector<T> &datos, Heap<T, Comp> &heap, int &alturaLlena) {
    heap.clear();
    heap.reiniciaComparaciones();

    for (int i = 0; i < (int)datos.size(); i++) {
        heap.push(datos[i]);
    }
    alturaLlena = heap.height();

    vector<T> ordenados;
    ordenados.reserve(datos.size());
    while (!heap.empty()) {
        ordenados.push_back(heap.top());
        heap.pop();
    }
    return ordenados;
}

#endif
