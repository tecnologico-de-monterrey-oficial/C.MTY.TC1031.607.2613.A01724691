#include <iostream>
#include "BST.h"
using namespace std;

int main() {
    BST<int> arbol;
    int opcion = 0;
    int dato;

    while (opcion != 9) {
        cout << "\n--- Arbol Binario de Busqueda ---" << endl;
        cout << "1. Insertar un valor" << endl;
        cout << "2. Mostrar recorridos (inorder, preorder, postorder)" << endl;
        cout << "3. Buscar un valor" << endl;
        cout << "4. Mostrar la altura del arbol" << endl;
        cout << "5. Mostrar los ancestros de un nodo" << endl;
        cout << "6. Consultar el nivel de un nodo" << endl;
        cout << "7. Eliminar un valor" << endl;
        cout << "8. Imprimir el arbol (y recorrido nivel por nivel)" << endl;
        cout << "9. Salir" << endl;
        cout << "Opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Opcion invalida" << endl;
            continue;
        }

        if (opcion == 1) {
            cout << "Valor a insertar: ";
            cin >> dato;
            if (arbol.find(dato)) {
                cout << "El valor " << dato << " ya existe, no se inserto" << endl;
            } else {
                arbol.insert(dato);
                cout << "Se inserto " << dato << endl;
            }
        } else if (opcion == 2) {
            if (arbol.isEmpty()) {
                cout << "El arbol esta vacio" << endl;
            } else {
                cout << "Inorder:   ";
                arbol.visit(2);
                cout << "Preorder:  ";
                arbol.visit(1);
                cout << "Postorder: ";
                arbol.visit(3);
            }
        } else if (opcion == 3) {
            cout << "Valor a buscar: ";
            cin >> dato;
            if (arbol.find(dato)) {
                cout << "El valor " << dato << " SI esta en el arbol" << endl;
            } else {
                cout << "El valor " << dato << " NO esta en el arbol" << endl;
            }
        } else if (opcion == 4) {
            cout << "Altura del arbol: " << arbol.height() << endl;
        } else if (opcion == 5) {
            cout << "Valor: ";
            cin >> dato;
            cout << "Ancestros de " << dato << ": ";
            arbol.ancestors(dato);
        } else if (opcion == 6) {
            cout << "Valor: ";
            cin >> dato;
            int nivel = arbol.whatLevelAmI(dato);
            if (nivel == -1) {
                cout << "El valor " << dato << " no esta en el arbol (-1)" << endl;
            } else {
                cout << "El valor " << dato << " esta en el nivel " << nivel << endl;
            }
        } else if (opcion == 7) {
            cout << "Valor a eliminar: ";
            cin >> dato;
            if (arbol.find(dato)) {
                arbol.remove(dato);
                cout << "Se elimino " << dato << endl;
            } else {
                cout << "El valor " << dato << " no esta en el arbol" << endl;
            }
        } else if (opcion == 8) {
            arbol.print();
            cout << "Nivel por nivel: ";
            arbol.visit(4);
        } else if (opcion != 9) {
            cout << "Opcion invalida" << endl;
        }
    }

    cout << "Adios!" << endl;
    return 0;
}
