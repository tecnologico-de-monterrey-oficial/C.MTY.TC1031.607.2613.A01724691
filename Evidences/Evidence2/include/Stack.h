#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include "LinkedList.h"
using namespace std;

// Pila construida sobre LinkedList.
// El tope de la pila es el head de la lista: push y pop son O(1).
template <typename T>
class Stack {
private:
    LinkedList<T> list;

public:
    void push(T data) { list.push_front(data); }

    T pop() {
        if (list.isEmpty()) {
            throw out_of_range("pop sobre una pila vacia");
        }
        return list.pop_front();
    }

    T peek() {
        if (list.isEmpty()) {
            throw out_of_range("peek sobre una pila vacia");
        }
        return list.front();
    }

    bool isEmpty() { return list.isEmpty(); }
    int size() { return list.getSize(); }
    void print() { list.print(); }
};

#endif
