#ifndef DoublyLinkedList_h
#define DoublyLinkedList_h

#include <iostream>
#include <stdexcept>
#include "NodeD.h"
using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    NodeD<T>* head;
    NodeD<T>* tail;
    int size = 0;
    NodeD<T>* getNode(int index);
    void removeNode(NodeD<T>* aux);
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~DoublyLinkedList() { clear(); }
    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
    void addFirst(T data);
    void addLast(T data);
    void insert(int index, T data);
    bool deleteData(T data);
    bool deleteAt(int index);
    T getData(int index);
    void updateData(T data, T newData);
    void updateAt(int index, T newData);
    int findData(T data);
    T& operator[](int index);
    void operator=(DoublyLinkedList<T>& other);
    void clear();
    void sort();
    void duplicate();
    void removeDuplicates();
    void print();
    void printReverse();
};

// Regresa el nodo de un índice, lanza excepción si no es válido
template <typename T>
NodeD<T>* DoublyLinkedList<T>::getNode(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Indice invalido");
    }
    NodeD<T>* aux = head;
    for (int i = 0; i < index; i++) {
        aux = aux->next;
    }
    return aux;
}

// Desconecta un nodo de la lista y lo libera
template <typename T>
void DoublyLinkedList<T>::removeNode(NodeD<T>* aux) {
    // si tiene anterior lo conecto con el siguiente, si no, era head
    if (aux->prev != nullptr) {
        aux->prev->next = aux->next;
    } else {
        head = aux->next;
    }
    // si tiene siguiente lo conecto con el anterior, si no, era tail
    if (aux->next != nullptr) {
        aux->next->prev = aux->prev;
    } else {
        tail = aux->prev;
    }
    delete aux;
    size--;
}

template <typename T>
void DoublyLinkedList<T>::addFirst(T data) {
    NodeD<T>* aux = new NodeD<T>(data);
    if (head == nullptr) {
        // lista vacía, head y tail apuntan al nuevo
        head = aux;
        tail = aux;
    } else {
        aux->next = head;
        head->prev = aux;
        head = aux;
    }
    size++;
}

template <typename T>
void DoublyLinkedList<T>::addLast(T data) {
    NodeD<T>* aux = new NodeD<T>(data);
    if (head == nullptr) {
        // lista vacía, head y tail apuntan al nuevo
        head = aux;
        tail = aux;
    } else {
        aux->prev = tail;
        tail->next = aux;
        tail = aux;
    }
    size++;
}

// Inserta después del índice dado
template <typename T>
void DoublyLinkedList<T>::insert(int index, T data) {
    NodeD<T>* aux = getNode(index);
    if (aux == tail) {
        addLast(data);
        return;
    }
    NodeD<T>* auxNew = new NodeD<T>(data, aux->next, aux);
    aux->next->prev = auxNew;
    aux->next = auxNew;
    size++;
}

template <typename T>
bool DoublyLinkedList<T>::deleteData(T data) {
    NodeD<T>* aux = head;
    while (aux != nullptr) {
        if (aux->data == data) {
            removeNode(aux);
            return true;
        }
        aux = aux->next;
    }
    return false;
}

template <typename T>
bool DoublyLinkedList<T>::deleteAt(int index) {
    if (index < 0 || index >= size) {
        return false;
    }
    removeNode(getNode(index));
    return true;
}

template <typename T>
T DoublyLinkedList<T>::getData(int index) {
    return getNode(index)->data;
}

template <typename T>
void DoublyLinkedList<T>::updateData(T data, T newData) {
    NodeD<T>* aux = head;
    while (aux != nullptr) {
        if (aux->data == data) {
            aux->data = newData;
            return;
        }
        aux = aux->next;
    }
    throw out_of_range("No existe el elemento");
}

template <typename T>
void DoublyLinkedList<T>::updateAt(int index, T newData) {
    getNode(index)->data = newData;
}

template <typename T>
int DoublyLinkedList<T>::findData(T data) {
    NodeD<T>* aux = head;
    int index = 0;
    while (aux != nullptr) {
        if (aux->data == data) {
            return index;
        }
        aux = aux->next;
        index++;
    }
    return -1;
}

// Regresa una referencia, sirve para leer y para cambiar el dato
template <typename T>
T& DoublyLinkedList<T>::operator[](int index) {
    return getNode(index)->data;
}

// Copia los datos de otra lista con nodos nuevos
template <typename T>
void DoublyLinkedList<T>::operator=(DoublyLinkedList<T>& other) {
    if (this == &other) {
        return;
    }
    clear();
    NodeD<T>* aux = other.head;
    while (aux != nullptr) {
        addLast(aux->data);
        aux = aux->next;
    }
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

// Bubble Sort intercambiando los datos de los nodos
template <typename T>
void DoublyLinkedList<T>::sort() {
    for (int i = 0; i < size - 1; i++) {
        NodeD<T>* aux = head;
        for (int j = 0; j < size - 1 - i; j++) {
            if (aux->next->data < aux->data) {
                T temp = aux->data;
                aux->data = aux->next->data;
                aux->next->data = temp;
            }
            aux = aux->next;
        }
    }
}

// 1->2->3 => 1->1->2->2->3->3
template <typename T>
void DoublyLinkedList<T>::duplicate() {
    int originalSize = size;
    for (int i = originalSize - 1; i >= 0; i--) {
        // de atrás hacia adelante para que los índices no se muevan
        insert(i, getData(i));
    }
}

// Ordena y luego borra los que son iguales al siguiente
template <typename T>
void DoublyLinkedList<T>::removeDuplicates() {
    sort();
    NodeD<T>* aux = head;
    while (aux != nullptr && aux->next != nullptr) {
        if (aux->data == aux->next->data) {
            removeNode(aux->next);
        } else {
            aux = aux->next;
        }
    }
}

template <typename T>
void DoublyLinkedList<T>::print() {
    NodeD<T>* aux = head;
    int index = 0;
    cout << "[ ";
    while (aux != nullptr) {
        cout << index << ":" << aux->data << " ";
        aux = aux->next;
        index++;
    }
    cout << "]  (size = " << size << ")" << endl;
}

// Imprime de tail a head usando prev
template <typename T>
void DoublyLinkedList<T>::printReverse() {
    NodeD<T>* aux = tail;
    cout << "[ ";
    while (aux != nullptr) {
        cout << aux->data << " ";
        aux = aux->prev;
    }
    cout << "]" << endl;
}

#endif /* DoublyLinkedList_h */
