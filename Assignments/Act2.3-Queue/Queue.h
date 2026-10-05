#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

struct Node {
    int valor;
    Node *siguiente;

    Node(int v) {
        valor = v;
        siguiente = NULL;
    }
};

class Queue {
private:
    Node *frente;
    Node *final;
    int size;

public:
    Queue() {
        frente = NULL;
        final = NULL;
        size = 0;
    }

    ~Queue() {
        Node *actual = frente;
        while (actual != NULL) {
            Node *temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        frente = NULL;
        final = NULL;
        size = 0;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return frente == NULL;
    }

    void enqueue(int valor) {
        Node *nuevo = new Node(valor);

        if (final == NULL) {
            frente = nuevo;
            final = nuevo;
        } else {
            final->siguiente = nuevo;
            final = nuevo;
        }

        size++;
    }

    int dequeue() {
        if (frente == NULL) {
            cout << "COLA VACIA" << endl;
            return -1;
        }

        Node *temp = frente;
        int valor = temp->valor;

        frente = frente->siguiente;
        if (frente == NULL) {
            final = NULL;
        }

        delete temp;
        size--;
        return valor;
    }

    int front() {
        if (frente == NULL) {
            cout << "COLA VACIA" << endl;
            return -1;
        }
        return frente->valor;
    }

    void print() {
        Node *actual = frente;

        cout << "frente -> [ ";
        while (actual != NULL) {
            cout << actual->valor << " ";
            actual = actual->siguiente;
        }
        cout << "] <- final  (size = " << size << ")" << endl;
    }
};

#endif
