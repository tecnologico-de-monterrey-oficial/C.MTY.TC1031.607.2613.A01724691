#ifndef STACK_H
#define STACK_H

#include <stdexcept>
using namespace std;

template <class T>
struct Node {
    T valor;
    Node<T> *siguiente;

    Node(T v) {
        valor = v;
        siguiente = NULL;
    }
};

template <class T>
class Stack {
private:
    Node<T> *tope;
    int size;

public:
    Stack() {
        tope = NULL;
        size = 0;
    }

    ~Stack() {
        while (tope != NULL) {
            Node<T> *temp = tope;
            tope = tope->siguiente;
            delete temp;
        }
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return tope == NULL;
    }

    // Agrega un elemento arriba del Stack
    void push(T valor) {
        Node<T> *nuevo = new Node<T>(valor);
        nuevo->siguiente = tope;
        tope = nuevo;
        size++;
    }

    // Borra el ultimo elemento agregado y regresa su valor
    T pop() {
        if (tope == NULL) {
            throw runtime_error("No se pudo borrar: el Stack esta vacio");
        }

        Node<T> *temp = tope;
        T valor = temp->valor;
        tope = tope->siguiente;

        delete temp;
        size--;
        return valor;
    }

    // Regresa el valor del ultimo elemento agregado
    T top() {
        if (tope == NULL) {
            throw runtime_error("No hay datos en el Stack");
        }
        return tope->valor;
    }
};

#endif
