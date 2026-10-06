#include <iostream>
#include <string>
#include "Stack.h"
using namespace std;

struct PaginaWeb {
    string titulo;
    string url;
};

int main() {
    Stack<PaginaWeb> historial;
    int opcion = 0;

    while (opcion != 5) {
        cout << "\n--- Historial del navegador ---" << endl;
        cout << "1. Visitar una nueva pagina" << endl;
        cout << "2. Retroceder a la pagina anterior" << endl;
        cout << "3. Ver la pagina actual" << endl;
        cout << "4. Mostrar cuantas paginas hay en el historial" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        try {
            if (opcion == 1) {
                PaginaWeb p;
                cout << "Titulo: ";
                cin.ignore();
                getline(cin, p.titulo);
                cout << "URL: ";
                getline(cin, p.url);
                historial.push(p);
                cout << "Visitando: " << p.titulo << endl;
            } else if (opcion == 2) {
                PaginaWeb p = historial.pop();
                cout << "Se cerro: " << p.titulo << " (" << p.url << ")" << endl;
            } else if (opcion == 3) {
                PaginaWeb p = historial.top();
                cout << "Pagina actual: " << p.titulo << " (" << p.url << ")" << endl;
            } else if (opcion == 4) {
                cout << "Paginas en el historial: " << historial.getSize() << endl;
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
