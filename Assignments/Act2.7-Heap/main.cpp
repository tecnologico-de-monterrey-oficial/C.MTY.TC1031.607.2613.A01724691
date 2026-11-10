#include <iostream>
#include "Heap.h"
using namespace std;

int main() {
    Heap<int> heap;
    int opcion = -1;
    int dato;

    while (opcion != 0) {
        cout << "\n--- Heap ---" << endl;
        cout << "Heap: ";
        heap.print();
        cout << "1. Push (agregar)" << endl;
        cout << "2. Pop (quitar el mayor)" << endl;
        cout << "3. Top (ver el mayor)" << endl;
        cout << "4. Esta vacio?" << endl;
        cout << "5. Tamano" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = -1;
            cout << "Opcion invalida" << endl;
            continue;
        }

        try {
            if (opcion == 1) {
                cout << "Dato: ";
                cin >> dato;
                heap.push(dato);
            } else if (opcion == 2) {
                cout << "Se quito " << heap.top() << endl;
                heap.pop();
            } else if (opcion == 3) {
                cout << "Top: " << heap.top() << endl;
            } else if (opcion == 4) {
                cout << (heap.isEmpty() ? "Si esta vacio" : "No esta vacio") << endl;
            } else if (opcion == 5) {
                cout << "Tamano: " << heap.getSize() << endl;
            } else if (opcion != 0) {
                cout << "Opcion invalida" << endl;
            }
        } catch (out_of_range &e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    cout << "Adios!" << endl;
    return 0;
}
