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
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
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

#endif
