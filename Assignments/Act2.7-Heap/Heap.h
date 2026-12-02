#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// Max Heap -> el mas grande siempre queda en la posicion 0
template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux, int n);
public:
    Heap() {};
    Heap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    vector<T> heapSort();
    void print();
    void printTree(int index, int space);
};

// shiftdown
// n = hasta donde llega el heap (lo necesito para el heapSort)
template <typename T>
void Heap<T>::shiftDown(int aux, int n) {
    // obtenemos el ultimo parent
    int lastParent = n / 2 - 1;
    while (aux <= lastParent) {
        // indice del primer hijo
        int first = aux * 2 + 1;
        int elder;
        if (first == n - 1) {
            // solo tiene un hijo
            elder = first;
        } else {
            // tiene dos hijos, vemos cual es mayor
            int second = aux * 2 + 2;
            elder = (heap[first] > heap[second]) ? first : second;
        }
        // si el hijo mayor es mas grande que aux los cambiamos
        if (heap[elder] > heap[aux]) {
            swap(aux, elder);
            aux = elder;
        } else {
            aux = lastParent + 1;
        }
    }
}

// constructor en base a una lista
template <typename T>
Heap<T>::Heap(vector<T> list) {
    heap = list;
    // desde el ultimo padre hasta la raiz
    int parent = (int)heap.size() / 2 - 1;
    while (parent >= 0) {
        shiftDown(parent, heap.size());
        parent--;
    }
}

template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void Heap<T>::push(T data) {
    // lo agrego al final
    heap.push_back(data);
    int index = heap.size() - 1;
    int father = (index - 1) / 2;
    // lo voy subiendo mientras sea mayor que su papa
    while (index > 0 && heap[index] > heap[father]) {
        swap(index, father);
        index = father;
        father = (index - 1) / 2;
    }
}

template <typename T>
T Heap<T>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        shiftDown(0, heap.size());
        return data;
    }
    throw out_of_range("Heap is empty");
}

template <typename T>
T Heap<T>::top() {
    if (heap.size() == 0) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}

template <typename T>
bool Heap<T>::empty() {
    return heap.size() == 0;
}

template <typename T>
int Heap<T>::size() {
    return heap.size();
}

// heapSort ascendente
// mando el mayor al final, achico el heap y vuelvo a acomodar
// lo hago sobre una copia para no perder el heap
template <typename T>
vector<T> Heap<T>::heapSort() {
    vector<T> copia = heap;
    for (int i = heap.size() - 1; i > 0; i--) {
        swap(0, i);
        shiftDown(0, i);
    }
    vector<T> ordenado = heap;
    heap = copia;
    return ordenado;
}

template <typename T>
void Heap<T>::print() {
    for (int i = 0; i < heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree
template <typename T>
void Heap<T>::printTree(int index, int space) {
    if (index >= heap.size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif /* Heap_h */
