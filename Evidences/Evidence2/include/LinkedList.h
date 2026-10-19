#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <stdexcept>
#include "Node.h"
using namespace std;

// Lista ligada simple con apuntadores a head y tail.
// push_front, push_back y pop_front son O(1).
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~LinkedList() { clear(); }

    // No se permite copiar la lista (evita liberar dos veces los mismos nodos)
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void push_front(T data);
    void push_back(T data);
    T pop_front();
    T front();
    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
    void clear();
    void print();
};

template <typename T>
void LinkedList<T>::push_front(T data) {
    // el nuevo nodo apunta al head actual
    head = new Node<T>(data, head);
    // si la lista estaba vacia, el nuevo nodo tambien es tail
    if (tail == nullptr) {
        tail = head;
    }
    size++;
}

template <typename T>
void LinkedList<T>::push_back(T data) {
    Node<T>* node = new Node<T>(data);
    if (tail == nullptr) {
        // lista vacia
        head = node;
        tail = node;
    } else {
        // gracias a tail no hay que recorrer la lista
        tail->next = node;
        tail = node;
    }
    size++;
}

template <typename T>
T LinkedList<T>::pop_front() {
    if (head == nullptr) {
        throw out_of_range("la lista esta vacia");
    }
    Node<T>* aux = head;
    T data = aux->data;
    head = head->next;
    // si era el unico elemento, tail tambien queda en nulo
    if (head == nullptr) {
        tail = nullptr;
    }
    delete aux;
    size--;
    return data;
}

template <typename T>
T LinkedList<T>::front() {
    if (head == nullptr) {
        throw out_of_range("la lista esta vacia");
    }
    return head->data;
}

template <typename T>
void LinkedList<T>::clear() {
    while (head != nullptr) {
        Node<T>* aux = head;
        head = head->next;
        delete aux;
    }
    tail = nullptr;
    size = 0;
}

template <typename T>
void LinkedList<T>::print() {
    cout << "[";
    Node<T>* aux = head;
    while (aux != nullptr) {
        cout << aux->data;
        aux = aux->next;
        if (aux != nullptr) {
            cout << " -> ";
        }
    }
    cout << "]" << endl;
}

#endif
