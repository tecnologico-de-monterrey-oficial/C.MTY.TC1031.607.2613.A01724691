#ifndef MERGESORT_H
#define MERGESORT_H

#include <vector>
using namespace std;

// Merge Sort estable. comp(a, b) es true si "a" va antes que "b".
// comparaciones cuenta cuantas veces se llamo a comp. O(n log n)

template <typename T, typename Comp>
void mezcla(vector<T> &datos, vector<T> &aux, int ini, int mid, int fin,
            Comp &comp, long long &comparaciones) {
    int i = ini;
    int j = mid + 1;
    int k = ini;
    while (i <= mid && j <= fin) {
        comparaciones++;
        // si el derecho NO va antes que el izquierdo se toma el izquierdo (estable)
        if (comp(datos[j], datos[i])) {
            aux[k++] = datos[j++];
        } else {
            aux[k++] = datos[i++];
        }
    }
    while (i <= mid) aux[k++] = datos[i++];
    while (j <= fin) aux[k++] = datos[j++];
    for (k = ini; k <= fin; k++) {
        datos[k] = aux[k];
    }
}

template <typename T, typename Comp>
void mergeSort(vector<T> &datos, vector<T> &aux, int ini, int fin,
               Comp &comp, long long &comparaciones) {
    if (ini >= fin) {
        return;
    }
    int mid = (ini + fin) / 2;
    mergeSort(datos, aux, ini, mid, comp, comparaciones);
    mergeSort(datos, aux, mid + 1, fin, comp, comparaciones);
    mezcla(datos, aux, ini, mid, fin, comp, comparaciones);
}

template <typename T, typename Comp>
long long mergeSort(vector<T> &datos, Comp comp) {
    long long comparaciones = 0;
    if (datos.size() > 1) {
        vector<T> aux(datos.size());
        mergeSort(datos, aux, 0, (int)datos.size() - 1, comp, comparaciones);
    }
    return comparaciones;
}

#endif
