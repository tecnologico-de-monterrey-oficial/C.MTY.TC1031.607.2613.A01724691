#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>
#include "LinkedList.h"
using namespace std;

// Fila construida sobre LinkedList.
// Se encola al final (tail) y se desencola al inicio (head): ambas O(1).
template <typename T>
class Queue {
private:
    LinkedList<T> list;

public:
    void enqueue(T data) { list.push_back(data); }

    T dequeue() {
        if (list.isEmpty()) {
            throw out_of_range("dequeue sobre una fila vacia");
        }
        return list.pop_front();
    }

    T front() {
        if (list.isEmpty()) {
            throw out_of_range("front sobre una fila vacia");
        }
        return list.front();
    }

    bool isEmpty() { return list.isEmpty(); }
    int size() { return list.getSize(); }
    void print() { list.print(); }
};

#endif
