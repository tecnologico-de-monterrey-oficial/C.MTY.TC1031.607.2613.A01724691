#ifndef Heap_H
#define Heap_H

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// Max-Heap: el dato más grande siempre está en la posición 0
// Para el nodo i: padre = (i - 1) / 2, hijo izq = 2i + 1, hijo der = 2i + 2
template <typename T>
class Heap {
private:
    vector<T> data;
    void swap(int a, int b);
public:
    Heap() {}
    void push(T value);
    void pop();
    T top();
    bool isEmpty() { return data.empty(); }
    int getSize() { return data.size(); }
    void print();
};

template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

// Agrega al final y lo sube mientras sea mayor que su padre
template <typename T>
void Heap<T>::push(T value) {
    data.push_back(value);
    int i = data.size() - 1;
    while (i > 0 && data[(i - 1) / 2] < data[i]) {
        swap(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

// Quita el mayor: pone el último en la raíz y lo baja mientras algún hijo sea mayor
template <typename T>
void Heap<T>::pop() {
    if (data.empty()) {
        throw out_of_range("El heap esta vacio");
    }
    data[0] = data.back();
    data.pop_back();

    int i = 0;
    int n = data.size();
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int bigger = i;
        if (left < n && data[bigger] < data[left]) bigger = left;
        if (right < n && data[bigger] < data[right]) bigger = right;
        if (bigger == i) break;
        swap(i, bigger);
        i = bigger;
    }
}

// Regresa el mayor sin quitarlo
template <typename T>
T Heap<T>::top() {
    if (data.empty()) {
        throw out_of_range("El heap esta vacio");
    }
    return data[0];
}

template <typename T>
void Heap<T>::print() {
    cout << "[ ";
    for (int i = 0; i < (int)data.size(); i++) {
        cout << data[i] << " ";
    }
    cout << "]  (size = " << data.size() << ")" << endl;
}

#endif
