#include <iostream>
#include <string>
#include "Queue.h"
using namespace std;

struct Cliente {
    string nombre;
    int boletos;
};

int main() {
    Queue<Cliente> fila;
    int opcion = 0;

    while (opcion != 5) {
        cout << "\n--- Taquilla de boletos ---" << endl;
        cout << "1. Llegada de un nuevo cliente" << endl;
        cout << "2. Atender al siguiente cliente" << endl;
        cout << "3. Ver al siguiente cliente" << endl;
        cout << "4. Mostrar cuantas personas hay en la fila" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        try {
            if (opcion == 1) {
                Cliente c;
                cout << "Nombre: ";
                cin.ignore();
                getline(cin, c.nombre);
                cout << "Boletos: ";
                cin >> c.boletos;
                fila.push(c);
                cout << c.nombre << " se formo en la fila." << endl;
            } else if (opcion == 2) {
                Cliente c = fila.pop();
                cout << "Atendido: " << c.nombre << " (" << c.boletos << " boletos)" << endl;
            } else if (opcion == 3) {
                Cliente c = fila.front();
                cout << "Siguiente: " << c.nombre << " (" << c.boletos << " boletos)" << endl;
            } else if (opcion == 4) {
                cout << "Personas en la fila: " << fila.getSize() << endl;
            } else if (opcion != 5) {
                cout << "Opcion invalida" << endl;
            }
        } catch (runtime_error &e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    cout << "Adios!" << endl;
    return 0;
}
