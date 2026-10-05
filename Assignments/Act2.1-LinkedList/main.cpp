#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "LinkedList.h"
using namespace std;

// Menu de operaciones (sirve para lista de int y de string)
template <typename T>
void menu(LinkedList<T> &lista) {
    LinkedList<T> copia;
    int opcion = -1;
    int pos;
    T valor, nuevo;

    while (opcion != 0) {
        cout << endl << "========== MENU ==========" << endl;
        cout << "Lista actual: ";
        lista.print();
        cout << " 1. Agregar al principio" << endl;
        cout << " 2. Agregar al final" << endl;
        cout << " 3. Insertar despues de un indice" << endl;
        cout << " 4. Borrar un elemento dado" << endl;
        cout << " 5. Borrar en una posicion" << endl;
        cout << " 6. Obtener elemento de una posicion" << endl;
        cout << " 7. Actualizar un elemento dado" << endl;
        cout << " 8. Actualizar elemento en una posicion" << endl;
        cout << " 9. Encontrar un elemento" << endl;
        cout << "10. Obtener elemento de una posicion (operador [])" << endl;
        cout << "11. Actualizar elemento de una posicion (operador [])" << endl;
        cout << "12. Igualar una lista con otra (operador =)" << endl;
        cout << " 0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Elemento: ";
            cin >> valor;
            lista.addFirst(valor);
            lista.print();
        } else if (opcion == 2) {
            cout << "Elemento: ";
            cin >> valor;
            lista.addLast(valor);
            lista.print();
        } else if (opcion == 3) {
            cout << "Indice: ";
            cin >> pos;
            cout << "Elemento: ";
            cin >> valor;
            lista.insertAfter(pos, valor);
            lista.print();
        } else if (opcion == 4) {
            cout << "Elemento a borrar: ";
            cin >> valor;
            lista.deleteData(valor);
            lista.print();
        } else if (opcion == 5) {
            cout << "Posicion: ";
            cin >> pos;
            lista.deleteAt(pos);
            lista.print();
        } else if (opcion == 6) {
            cout << "Posicion: ";
            cin >> pos;
            if (pos >= 0 && pos < lista.getSize()) {
                cout << "getData(" << pos << ") = " << lista.getData(pos) << endl;
            } else {
                cout << "POSICION INVALIDA" << endl;
            }
        } else if (opcion == 7) {
            cout << "Elemento a cambiar: ";
            cin >> valor;
            cout << "Nuevo valor: ";
            cin >> nuevo;
            lista.updateData(valor, nuevo);
            lista.print();
        } else if (opcion == 8) {
            cout << "Posicion: ";
            cin >> pos;
            cout << "Nuevo valor: ";
            cin >> nuevo;
            lista.updateAt(pos, nuevo);
            lista.print();
        } else if (opcion == 9) {
            cout << "Elemento a buscar: ";
            cin >> valor;
            pos = lista.findData(valor);
            if (pos == -1) {
                cout << "NO EXISTE EL ELEMENTO" << endl;
            } else {
                cout << "Esta en la posicion " << pos << endl;
            }
        } else if (opcion == 10) {
            cout << "Posicion: ";
            cin >> pos;
            if (pos >= 0 && pos < lista.getSize()) {
                cout << "lista[" << pos << "] = " << lista[pos] << endl;
            } else {
                cout << "POSICION INVALIDA" << endl;
            }
        } else if (opcion == 11) {
            cout << "Posicion: ";
            cin >> pos;
            cout << "Nuevo valor: ";
            cin >> nuevo;
            if (pos >= 0 && pos < lista.getSize()) {
                lista[pos] = nuevo;
                lista.print();
            } else {
                cout << "POSICION INVALIDA" << endl;
            }
        } else if (opcion == 12) {
            copia = lista;
            cout << "copia = lista" << endl;
            cout << "Lista: ";
            lista.print();
            cout << "Copia: ";
            copia.print();

            // Si borro algo de la copia, la lista original no cambia
            if (!copia.isEmpty()) {
                copia.deleteAt(0);
                cout << "Borro la posicion 0 solo de la copia:" << endl;
                cout << "Lista: ";
                lista.print();
                cout << "Copia: ";
                copia.print();
            }
        } else if (opcion == 0) {
            cout << "Adios" << endl;
        } else {
            cout << "OPCION INVALIDA" << endl;
        }
    }
}

int main() {
    srand(time(NULL));

    int tipo, forma, n;

    cout << "De que tipo quieres la lista?" << endl;
    cout << "1. int" << endl;
    cout << "2. string" << endl;
    cout << "Opcion: ";
    cin >> tipo;
    while (tipo != 1 && tipo != 2) {
        cout << "Opcion invalida, escribe 1 o 2: ";
        cin >> tipo;
    }

    cout << "Como quieres llenar la lista?" << endl;
    cout << "1. Datos aleatorios" << endl;
    cout << "2. Datos capturados" << endl;
    cout << "Opcion: ";
    cin >> forma;
    while (forma != 1 && forma != 2) {
        cout << "Opcion invalida, escribe 1 o 2: ";
        cin >> forma;
    }

    cout << "Cuantos elementos? ";
    cin >> n;

    if (tipo == 1) {
        LinkedList<int> lista;
        for (int i = 0; i < n; i++) {
            int dato;
            if (forma == 1) {
                dato = rand() % 100 + 1;
            } else {
                cout << "Elemento " << i << ": ";
                cin >> dato;
            }
            lista.addLast(dato);
        }
        menu(lista);
    } else {
        string palabras[10] = {"perro", "gato", "casa", "arbol", "sol",
                               "luna", "mesa", "libro", "flor", "auto"};
        LinkedList<string> lista;
        for (int i = 0; i < n; i++) {
            string dato;
            if (forma == 1) {
                dato = palabras[rand() % 10];
            } else {
                cout << "Elemento " << i << ": ";
                cin >> dato;
            }
            lista.addLast(dato);
        }
        menu(lista);
    }

    return 0;
}
