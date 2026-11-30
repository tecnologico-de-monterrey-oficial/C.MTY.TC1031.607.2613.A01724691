#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include "NodeBST.h"
using namespace std;

// Par (llave, contador) que regresa el recorrido inorden
template <typename T>
struct Conteo {
    T llave;
    int total;
};

// BST con contador de apariciones.
// Si se inserta una llave que ya existe NO se crea otro nodo, solo se
// incrementa su contador. T solo necesita operator<.
template <typename T>
class BST {
private:
    NodeBST<T>* root;
    int numNodos;

    void destroy(NodeBST<T>* node);
    int height(NodeBST<T>* node);
    void inorden(NodeBST<T>* node, vector<Conteo<T> > &salida);

public:
    BST() : root(nullptr), numNodos(0) {}
    ~BST() { destroy(root); }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(T data);
    int search(T data, int &comparaciones);
    int size() { return numNodos; }
    bool empty() { return root == nullptr; }
    int height() { return height(root); }
    vector<Conteo<T> > inorden();
};

template <typename T>
void BST<T>::destroy(NodeBST<T>* node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

// Inserta iterativo. Si la llave ya existe incrementa el contador. O(altura)
template <typename T>
void BST<T>::insert(T data) {
    if (root == nullptr) {
        root = new NodeBST<T>(data);
        numNodos++;
        return;
    }
    NodeBST<T>* aux = root;
    while (true) {
        if (data < aux->data) {
            if (aux->left == nullptr) {
                aux->left = new NodeBST<T>(data);
                numNodos++;
                return;
            }
            aux = aux->left;
        } else if (aux->data < data) {
            if (aux->right == nullptr) {
                aux->right = new NodeBST<T>(data);
                numNodos++;
                return;
            }
            aux = aux->right;
        } else {
            // ya existe: solo se cuenta
            aux->contador++;
            return;
        }
    }
}

// Regresa cuantas veces se inserto la llave (0 si no esta).
// En "comparaciones" deja cuantos nodos se compararon con la llave
// (una comparacion por nodo visitado). O(altura)
template <typename T>
int BST<T>::search(T data, int &comparaciones) {
    comparaciones = 0;
    NodeBST<T>* aux = root;
    while (aux != nullptr) {
        comparaciones++;
        if (data < aux->data) {
            aux = aux->left;
        } else if (aux->data < data) {
            aux = aux->right;
        } else {
            return aux->contador;
        }
    }
    return 0;
}

// Altura = numero de niveles (arbol vacio = 0)
template <typename T>
int BST<T>::height(NodeBST<T>* node) {
    if (node == nullptr) {
        return 0;
    }
    int izq = height(node->left);
    int der = height(node->right);
    return 1 + (izq > der ? izq : der);
}

// Recorrido inorden: las llaves salen de menor a mayor
template <typename T>
void BST<T>::inorden(NodeBST<T>* node, vector<Conteo<T> > &salida) {
    if (node == nullptr) {
        return;
    }
    inorden(node->left, salida);
    Conteo<T> c;
    c.llave = node->data;
    c.total = node->contador;
    salida.push_back(c);
    inorden(node->right, salida);
}

template <typename T>
vector<Conteo<T> > BST<T>::inorden() {
    vector<Conteo<T> > salida;
    salida.reserve(numNodos);
    inorden(root, salida);
    return salida;
}

#endif
