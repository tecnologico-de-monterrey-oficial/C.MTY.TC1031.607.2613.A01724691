#ifndef MinHeap_h
#define MinHeap_h

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// Min Heap, es lo mismo que el Heap pero al reves
// aqui el mas chico es el que tiene mayor prioridad
template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux, int n);
public:
    MinHeap() {};
    MinHeap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    vector<T> heapSort();
    void print();
    void printTree(int index, int space);
};

template <typename T>
void MinHeap<T>::shiftDown(int aux, int n) {
    int lastParent = n / 2 - 1;
    while (aux <= lastParent) {
        int left = aux * 2 + 1;
        int right = aux * 2 + 2;
        // buscamos el hijo mas chico
        int menor = left;
        if (right < n && heap[right] < heap[left]) {
            menor = right;
        }
        if (heap[menor] < heap[aux]) {
            swap(aux, menor);
            aux = menor;
        } else {
            break;
        }
    }
}

template <typename T>
MinHeap<T>::MinHeap(vector<T> list) {
    heap = list;
    for (int i = (int)heap.size() / 2 - 1; i >= 0; i--) {
        shiftDown(i, heap.size());
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void MinHeap<T>::push(T data) {
    heap.push_back(data);
    int index = heap.size() - 1;
    // sube mientras sea mas chico que el papa
    while (index > 0 && heap[index] < heap[(index - 1) / 2]) {
        swap(index, (index - 1) / 2);
        index = (index - 1) / 2;
    }
}

template <typename T>
T MinHeap<T>::pop() {
    if (empty()) {
        throw out_of_range("MinHeap is empty");
    }
    T data = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    shiftDown(0, heap.size());
    return data;
}

template <typename T>
T MinHeap<T>::top() {
    if (empty()) {
        throw out_of_range("MinHeap is empty");
    }
    return heap[0];
}

template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() {
    return heap.size();
}

// heapSort descendente (igual que en el max pero como el chico
// se va al final queda de mayor a menor)
template <typename T>
vector<T> MinHeap<T>::heapSort() {
    vector<T> copia = heap;
    for (int i = heap.size() - 1; i > 0; i--) {
        swap(0, i);
        shiftDown(0, i);
    }
    vector<T> res = heap;
    heap = copia;
    return res;
}

template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) {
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

#endif /* MinHeap_h */
