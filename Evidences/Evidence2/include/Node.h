#ifndef NODE_H
#define NODE_H

// Nodo para la lista ligada simple (y por lo tanto para Stack y Queue)
template <typename T>
struct Node {
    T data;
    Node<T>* next;

    Node(const T& value) : data(value), next(nullptr) {}
    Node(const T& value, Node<T>* nextNode) : data(value), next(nextNode) {}
};

// Nodo para la lista doblemente ligada
template <typename T>
struct NodeD {
    T data;
    NodeD<T>* prev;
    NodeD<T>* next;

    NodeD(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

#endif
