#ifndef QUEUE_H
#define QUEUE_H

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
class Queue {
private:
    Node<T> *frente;
    Node<T> *final;
    int size;

public:
    Queue() {
        frente = NULL;
        final = NULL;
        size = 0;
    }

    ~Queue() {
        while (frente != NULL) {
            Node<T> *temp = frente;
            frente = frente->siguiente;
            delete temp;
        }
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return frente == NULL;
    }

    // Agrega un elemento al final del Queue
    void push(T valor) {
        Node<T> *nuevo = new Node<T>(valor);

        if (final == NULL) {
            frente = nuevo;
        } else {
            final->siguiente = nuevo;
        }
        final = nuevo;
        size++;
    }

    // Borra el primer elemento agregado y regresa su valor
    T pop() {
        if (frente == NULL) {
            throw runtime_error("No se pudo borrar: el Queue esta vacio");
        }

        Node<T> *temp = frente;
        T valor = temp->valor;

        frente = frente->siguiente;
        if (frente == NULL) {
            final = NULL;
        }

        delete temp;
        size--;
        return valor;
    }

    // Regresa el valor del primer elemento agregado
    T front() {
        if (frente == NULL) {
            throw runtime_error("No hay datos en el Queue");
        }
        return frente->valor;
    }
};

#endif
