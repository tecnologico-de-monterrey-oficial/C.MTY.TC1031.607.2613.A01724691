#if !defined(BST_H)
#define BST_H

#include <iostream>
#include <string>
#include <queue>
#include <stdexcept>
#include "NodeT.h"
using namespace std;

template <typename T>
class BST {
private:
    NodeT<T>* root;
    void destroy(NodeT<T>* node);
    void printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot);
    void preOrder(NodeT<T>* node);
    void inOrder(NodeT<T>* node);
    void postOrder(NodeT<T>* node);
    void levelByLevel();
    int height(NodeT<T>* node);
public:
    BST() : root(nullptr) {}
    ~BST();
    bool isEmpty();
    void insert(T data);
    bool find(T data);
    void print();
    void visit(int method);
    void remove(T data);
    int height();
    void ancestors(T data);
    int whatLevelAmI(T data);
};

template <typename T>
BST<T>::~BST() {
    // liberamos todos los nodos empezando por root
    destroy(root);
}

template <typename T>
void BST<T>::destroy(NodeT<T>* node) {
    if (node != nullptr) {
        // borramos primero los hijos y luego el nodo (postOrder)
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

template <typename T>
bool BST<T>::isEmpty() {
    return root == nullptr;
}

template <typename T>
void BST<T>::insert(T data) {
    // Validamos si el árbol está vacío
    if (root == nullptr) {
        // el árbol está vacío
        // apuntamos root al nuevo nodo
        root = new NodeT<T>(data);
    } else {
        // el árbol no está vacío
        // creamos un apuntador aux igual a root
        NodeT<T>* aux = root;
        // creamos un apuntador father igual a root
        NodeT<T>* father = root;
        // itero en el árbol hasta encontrar donde voy a insertar el nodo
        while (aux != nullptr) {
            // valido si aux->data es igual a data
            if (aux->data == data) {
                // son iguales, no se permiten repetidos
                return;
            } else {
                // hacemos father igual a aux
                father = aux;
                // recorremos aux
                if (data < aux->data) {
                    aux = aux->left;
                } else {
                    aux = aux->right;
                }
            }
        }
        // inserto el nodo en el lado correspondiente
        if (data < father->data) {
            // el nodo va al lado izquierdo de father
            father->left = new NodeT<T>(data);
        } else {
            // el nodo va al lado derecho de father
            father->right = new NodeT<T>(data);
        }
    }
}

template <typename T>
bool BST<T>::find(T data) {
    // creamos un apuntador aux igual a root
    NodeT<T>* aux = root;
    // itero en el árbol hasta encontrar el nodo a buscar o que no lo encuentre
    while (aux != nullptr) {
        // valido si aux->data es igual a data
        if (aux->data == data) {
            // son iguales, regreso true
            return true;
        } else {
            // recorremos aux
            if (data < aux->data) {
                aux = aux->left;
            } else {
                aux = aux->right;
            }
        }
    }
    // no se encontró el dato a buscar (o el árbol está vacío), regreso false
    return false;
}

template <typename T>
void BST<T>::remove(T data) {
    // creamos un apuntador aux igual a root y un apuntador father en nulo
    NodeT<T>* aux = root;
    NodeT<T>* father = nullptr;
    // buscamos el nodo a borrar guardando a su padre
    while (aux != nullptr && aux->data != data) {
        father = aux;
        aux = (data < aux->data) ? aux->left : aux->right;
    }
    // validamos si se encontró el nodo
    if (aux == nullptr) {
        // no se encontró el dato a borrar, arrojamos una excepción
        throw out_of_range("El nodo a borrar no existe");
    }
    // validamos si tiene dos hijos
    if (aux->left != nullptr && aux->right != nullptr) {
        // aux tiene dos hijos
        // buscamos el más grande del lado izquierdo guardando a su padre
        NodeT<T>* fatherRemove = aux;
        NodeT<T>* auxRemove = aux->left;
        while (auxRemove->right != nullptr) {
            // recorremos los apuntadores hacia la derecha
            fatherRemove = auxRemove;
            auxRemove = auxRemove->right;
        }
        // copiamos el valor del más grande del lado izquierdo en aux
        aux->data = auxRemove->data;
        // conectamos el hijo izquierdo de auxRemove (si tiene) con su padre
        if (fatherRemove == aux) {
            // el más grande es aux->left
            fatherRemove->left = auxRemove->left;
        } else {
            fatherRemove->right = auxRemove->left;
        }
        // removemos auxRemove
        delete auxRemove;
        return;
    }
    // aux tiene uno o ningún hijo
    // guardamos al hijo que tenga (o nulo si no tiene)
    NodeT<T>* child = (aux->left != nullptr) ? aux->left : aux->right;
    // validamos si el nodo a borrar es root
    if (father == nullptr) {
        // movemos root al hijo
        root = child;
    } else if (father->left == aux) {
        // aux está a la izquierda de father
        father->left = child;
    } else {
        // aux está a la derecha de father
        father->right = child;
    }
    // removemos aux
    delete aux;
}

template <typename T>
void BST<T>::printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() {
    if (root == nullptr) {
        cout << "(arbol vacio)" << endl;
        return;
    }
    printTree(root, "", false, true);
}

template <typename T>
void BST<T>::preOrder(NodeT<T>* node) {
    if (node != nullptr) {
        // imprimimos data
        cout << node->data << " ";
        // hacemos preOrder con left
        preOrder(node->left);
        // hacemos preOrder con right
        preOrder(node->right);
    }
}

template <typename T>
void BST<T>::inOrder(NodeT<T>* node) {
    if (node != nullptr) {
        // hacemos inOrder con left
        inOrder(node->left);
        // imprimimos data
        cout << node->data << " ";
        // hacemos inOrder con right
        inOrder(node->right);
    }
}

template <typename T>
void BST<T>::postOrder(NodeT<T>* node) {
    if (node != nullptr) {
        // hacemos postOrder con left
        postOrder(node->left);
        // hacemos postOrder con right
        postOrder(node->right);
        // imprimimos data
        cout << node->data << " ";
    }
}

template <typename T>
void BST<T>::levelByLevel() {
    // validamos que el árbol no este vacío
    if (root != nullptr) {
        // creamos una fila y metemos root
        queue<NodeT<T>*> q;
        q.push(root);
        // mientras la fila tenga nodos
        while (!q.empty()) {
            // sacamos el primero y lo imprimimos
            NodeT<T>* aux = q.front();
            q.pop();
            cout << aux->data << " ";
            // metemos a sus hijos a la fila
            if (aux->left != nullptr) q.push(aux->left);
            if (aux->right != nullptr) q.push(aux->right);
        }
    }
}

template <typename T>
void BST<T>::visit(int method) {
    // 1 = preOrder, 2 = inOrder, 3 = postOrder, 4 = level by level
    if (method == 1) {
        preOrder(root);
    }
    if (method == 2) {
        inOrder(root);
    }
    if (method == 3) {
        postOrder(root);
    }
    if (method == 4) {
        levelByLevel();
    }
    cout << endl;
}

template <typename T>
int BST<T>::height(NodeT<T>* node) {
    // un árbol vacío tiene altura 0
    if (node == nullptr) {
        return 0;
    }
    // calculamos la altura de cada lado
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);
    // la altura es 1 más la del lado más alto
    return 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);
}

template <typename T>
int BST<T>::height() {
    return height(root);
}

template <typename T>
void BST<T>::ancestors(T data) {
    // validamos que el dato exista en el árbol
    if (!find(data)) {
        cout << "El dato no esta en el arbol" << endl;
        return;
    }
    // validamos si el dato es root
    if (root->data == data) {
        cout << "Es la raiz, no tiene ancestros" << endl;
        return;
    }
    // creamos un apuntador aux igual a root
    NodeT<T>* aux = root;
    // bajamos por el árbol imprimiendo cada nodo hasta llegar al dato
    while (aux->data != data) {
        cout << aux->data << " ";
        aux = (data < aux->data) ? aux->left : aux->right;
    }
    cout << endl;
}

template <typename T>
int BST<T>::whatLevelAmI(T data) {
    // creamos un apuntador aux igual a root
    NodeT<T>* aux = root;
    // root está en el nivel 1
    int level = 1;
    // itero en el árbol hasta encontrar el dato o que no lo encuentre
    while (aux != nullptr) {
        // valido si aux->data es igual a data
        if (aux->data == data) {
            // son iguales, regreso el nivel
            return level;
        }
        // recorremos aux y aumentamos el nivel
        aux = (data < aux->data) ? aux->left : aux->right;
        level++;
    }
    // no se encontró el dato
    return -1;
}

#endif // BST_H
