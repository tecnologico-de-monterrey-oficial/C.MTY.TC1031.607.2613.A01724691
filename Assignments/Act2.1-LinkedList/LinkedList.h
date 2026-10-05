#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
using namespace std;

template <typename T>
struct Node {
    T valor;
    Node<T> *siguiente;

    Node(T v) {
        valor = v;
        siguiente = NULL;
    }
};

template <typename T>
class LinkedList {
private:
    Node<T> *cabeza;
    int size;

public:
    LinkedList() {
        cabeza = NULL;
        size = 0;
    }

    ~LinkedList() {
        clear();
    }

    // Borra todos los nodos
    void clear() {
        Node<T> *actual = cabeza;
        while (actual != NULL) {
            Node<T> *temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        cabeza = NULL;
        size = 0;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return cabeza == NULL;
    }

    // Agrega al principio
    void addFirst(T valor) {
        Node<T> *nuevo = new Node<T>(valor);
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
        size++;
    }

    // Agrega al final
    void addLast(T valor) {
        Node<T> *nuevo = new Node<T>(valor);

        if (cabeza == NULL) {
            cabeza = nuevo;
            size++;
            return;
        }

        Node<T> *actual = cabeza;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
        size++;
    }

    // Inserta despues del indice dado
    void insertAfter(int pos, T valor) {
        if (pos < 0 || pos >= size) {
            cout << "POSICION INVALIDA" << endl;
            return;
        }

        Node<T> *actual = cabeza;
        for (int i = 0; i < pos; i++) {
            actual = actual->siguiente;
        }

        Node<T> *nuevo = new Node<T>(valor);
        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
        size++;
    }

    // Borra un elemento dado
    void deleteData(T valor) {
        if (cabeza == NULL) {
            cout << "LISTA VACIA" << endl;
            return;
        }

        if (cabeza->valor == valor) {
            Node<T> *temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
            size--;
            return;
        }

        Node<T> *actual = cabeza;
        while (actual->siguiente != NULL) {
            if (actual->siguiente->valor == valor) {
                Node<T> *temp = actual->siguiente;
                actual->siguiente = temp->siguiente;
                delete temp;
                size--;
                return;
            }
            actual = actual->siguiente;
        }

        cout << "NO EXISTE EL ELEMENTO" << endl;
    }

    // Borra el elemento en una posicion
    void deleteAt(int pos) {
        if (pos < 0 || pos >= size) {
            cout << "POSICION INVALIDA" << endl;
            return;
        }

        if (pos == 0) {
            Node<T> *temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
            size--;
            return;
        }

        Node<T> *actual = cabeza;
        for (int i = 0; i < pos - 1; i++) {
            actual = actual->siguiente;
        }
        Node<T> *temp = actual->siguiente;
        actual->siguiente = temp->siguiente;
        delete temp;
        size--;
    }

    // Regresa el elemento de una posicion
    T getData(int pos) {
        if (pos < 0 || pos >= size) {
            cout << "POSICION INVALIDA" << endl;
            return T();
        }

        Node<T> *actual = cabeza;
        for (int i = 0; i < pos; i++) {
            actual = actual->siguiente;
        }
        return actual->valor;
    }

    // Cambia un elemento dado por otro
    void updateData(T viejo, T nuevo) {
        Node<T> *actual = cabeza;
        while (actual != NULL) {
            if (actual->valor == viejo) {
                actual->valor = nuevo;
                return;
            }
            actual = actual->siguiente;
        }
        cout << "NO EXISTE EL ELEMENTO" << endl;
    }

    // Cambia el elemento de una posicion
    void updateAt(int pos, T nuevo) {
        if (pos < 0 || pos >= size) {
            cout << "POSICION INVALIDA" << endl;
            return;
        }

        Node<T> *actual = cabeza;
        for (int i = 0; i < pos; i++) {
            actual = actual->siguiente;
        }
        actual->valor = nuevo;
    }

    // Regresa la posicion de un elemento, o -1 si no esta
    int findData(T valor) {
        Node<T> *actual = cabeza;
        int pos = 0;

        while (actual != NULL) {
            if (actual->valor == valor) {
                return pos;
            }
            actual = actual->siguiente;
            pos++;
        }

        return -1;
    }

    // lista[pos] sirve para leer y para cambiar el valor
    // (antes de usarlo hay que revisar que pos sea valida)
    T &operator[](int pos) {
        Node<T> *actual = cabeza;
        for (int i = 0; i < pos; i++) {
            actual = actual->siguiente;
        }
        return actual->valor;
    }

    // lista1 = lista2 copia todos los datos (nodos nuevos)
    void operator=(LinkedList<T> &otra) {
        if (this == &otra) {
            return;
        }

        clear();
        Node<T> *actual = otra.cabeza;
        while (actual != NULL) {
            addLast(actual->valor);
            actual = actual->siguiente;
        }
    }

    void print() {
        Node<T> *actual = cabeza;
        int i = 0;

        cout << "[ ";
        while (actual != NULL) {
            cout << i << ":" << actual->valor << " ";
            actual = actual->siguiente;
            i++;
        }
        cout << "]  (size = " << size << ")" << endl;
    }
};

#endif
