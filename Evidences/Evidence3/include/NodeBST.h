#ifndef NODEBST_H
#define NODEBST_H

// Nodo del BST: guarda la llave y cuantas veces se ha insertado
template <typename T>
struct NodeBST {
    T data;
    int contador;
    NodeBST<T>* left;
    NodeBST<T>* right;

    NodeBST(const T &value) : data(value), contador(1), left(nullptr), right(nullptr) {}
};

#endif
