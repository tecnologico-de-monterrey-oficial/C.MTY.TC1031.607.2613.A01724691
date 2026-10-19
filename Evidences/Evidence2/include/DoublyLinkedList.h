#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
#include <stdexcept>
#include "Node.h"
using namespace std;

// Lista doblemente ligada con head y tail.
// addFirst, addLast, insertAfter y deleteNode son O(1) porque reciben
// el nodo directamente y no tienen que recorrer la lista.
template <typename T>
class DoublyLinkedList {
private:
    NodeD<T>* head;
    NodeD<T>* tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0), comparaciones(0), profundidadMax(0) {}
    ~DoublyLinkedList() { clear(); }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void addFirst(T data);
    void addLast(T data);
    void insertAfter(NodeD<T>* node, T data);
    void deleteNode(NodeD<T>* node);
    NodeD<T>* find(T data);

    NodeD<T>* getHead() { return head; }
    NodeD<T>* getTail() { return tail; }
    int getSize() { return size; }
    bool isEmpty() { return size == 0; }

    void clear();
    void printForward();
    void printBackward();

    bool estaOrdenada();
    void mergeSort();

    // estadisticas del ultimo mergeSort
    long long comparaciones;
    int profundidadMax;

private:
    NodeD<T>* ordenar(NodeD<T>* inicio, int n, int nivel);
    NodeD<T>* mezclar(NodeD<T>* a, NodeD<T>* b);
};

template <typename T>
void DoublyLinkedList<T>::addFirst(T data) {
    NodeD<T>* node = new NodeD<T>(data);
    if (head == nullptr) {
        head = node;
        tail = node;
    } else {
        node->next = head;
        head->prev = node;
        head = node;
    }
    size++;
}

template <typename T>
void DoublyLinkedList<T>::addLast(T data) {
    NodeD<T>* node = new NodeD<T>(data);
    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    size++;
}

// Inserta un nodo nuevo despues de 'node'. 'node' debe pertenecer a esta lista.
template <typename T>
void DoublyLinkedList<T>::insertAfter(NodeD<T>* node, T data) {
    if (node == nullptr) {
        throw invalid_argument("insertAfter recibio un nodo nulo");
    }
    if (node == tail) {
        addLast(data);
        return;
    }
    NodeD<T>* nuevo = new NodeD<T>(data);
    nuevo->prev = node;
    nuevo->next = node->next;
    node->next->prev = nuevo;
    node->next = nuevo;
    size++;
}

// Elimina 'node' de la lista. 'node' debe pertenecer a esta lista.
template <typename T>
void DoublyLinkedList<T>::deleteNode(NodeD<T>* node) {
    if (node == nullptr) {
        throw invalid_argument("deleteNode recibio un nodo nulo");
    }
    // conectar el anterior con el siguiente (o mover head)
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        head = node->next;
    }
    // conectar el siguiente con el anterior (o mover tail)
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        tail = node->prev;
    }
    delete node;
    size--;
}

// Regresa el primer nodo con ese dato, o nullptr si no existe. O(n).
template <typename T>
NodeD<T>* DoublyLinkedList<T>::find(T data) {
    NodeD<T>* aux = head;
    while (aux != nullptr) {
        if (aux->data == data) {
            return aux;
        }
        aux = aux->next;
    }
    return nullptr;
}

template <typename T>
void DoublyLinkedList<T>::clear() {
    while (head != nullptr) {
        NodeD<T>* aux = head;
        head = head->next;
        delete aux;
    }
    tail = nullptr;
    size = 0;
}

template <typename T>
void DoublyLinkedList<T>::printForward() {
    cout << "[";
    NodeD<T>* aux = head;
    while (aux != nullptr) {
        cout << aux->data;
        aux = aux->next;
        if (aux != nullptr) {
            cout << " <-> ";
        }
    }
    cout << "]" << endl;
}

template <typename T>
void DoublyLinkedList<T>::printBackward() {
    cout << "[";
    NodeD<T>* aux = tail;
    while (aux != nullptr) {
        cout << aux->data;
        aux = aux->prev;
        if (aux != nullptr) {
            cout << " <-> ";
        }
    }
    cout << "]" << endl;
}

// true si cada elemento es mayor o igual que el anterior
template <typename T>
bool DoublyLinkedList<T>::estaOrdenada() {
    NodeD<T>* aux = head;
    while (aux != nullptr && aux->next != nullptr) {
        if (aux->next->data < aux->data) {
            return false;
        }
        aux = aux->next;
    }
    return true;
}

// Merge Sort sobre los mismos nodos de la lista (no se copia a un arreglo).
template <typename T>
void DoublyLinkedList<T>::mergeSort() {
    comparaciones = 0;
    profundidadMax = 0;
    if (head == nullptr) {
        return;
    }
    // mientras se ordena solo usamos los next
    head = ordenar(head, size, 1);

    // al final arreglamos los prev y el tail
    NodeD<T>* anterior = nullptr;
    NodeD<T>* aux = head;
    while (aux != nullptr) {
        aux->prev = anterior;
        anterior = aux;
        aux = aux->next;
    }
    tail = anterior;
}

// Ordena los n nodos que empiezan en 'inicio' y regresa el nuevo inicio
template <typename T>
NodeD<T>* DoublyLinkedList<T>::ordenar(NodeD<T>* inicio, int n, int nivel) {
    if (nivel > profundidadMax) {
        profundidadMax = nivel;
    }
    // caso base: 0 o 1 nodo ya esta ordenado
    if (n <= 1) {
        return inicio;
    }

    // buscamos el ultimo nodo de la mitad izquierda y cortamos ahi
    int mitad = n / 2;
    NodeD<T>* finIzq = inicio;
    for (int i = 1; i < mitad; i++) {
        finIzq = finIzq->next;
    }
    NodeD<T>* inicioDer = finIzq->next;
    finIzq->next = nullptr;

    // ordenamos cada mitad y las mezclamos
    NodeD<T>* izq = ordenar(inicio, mitad, nivel + 1);
    NodeD<T>* der = ordenar(inicioDer, n - mitad, nivel + 1);
    return mezclar(izq, der);
}

// Junta dos listas ordenadas en una sola lista ordenada
template <typename T>
NodeD<T>* DoublyLinkedList<T>::mezclar(NodeD<T>* a, NodeD<T>* b) {
    NodeD<T>* inicio = nullptr;
    NodeD<T>* fin = nullptr;

    while (a != nullptr && b != nullptr) {
        comparaciones++;
        NodeD<T>* menor;
        // si son iguales tomamos el de 'a' para respetar el orden de llegada
        if (b->data < a->data) {
            menor = b;
            b = b->next;
        } else {
            menor = a;
            a = a->next;
        }
        // pegamos 'menor' al final del resultado
        if (inicio == nullptr) {
            inicio = menor;
        } else {
            fin->next = menor;
        }
        fin = menor;
    }

    // lo que sobre de a o de b ya esta ordenado, se pega completo
    if (a != nullptr) {
        fin->next = a;
    } else {
        fin->next = b;
    }
    return inicio;
}

#endif
