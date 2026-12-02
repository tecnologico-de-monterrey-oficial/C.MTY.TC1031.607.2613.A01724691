#include <iostream>
#include <vector>
using namespace std;
#include "Heap.h"
#include "MinHeap.h"

int main() {

    Heap<int> heap;
    MinHeap<int> minHeap;
    int opcion = 0;
    int tipo, dato;

    while (opcion != 7) {
        cout << endl;
        cout << "MaxHeap: ";
        heap.print();
        cout << "MinHeap: ";
        minHeap.print();
        cout << "----- MENU -----" << endl;
        cout << "1. Insertar" << endl;
        cout << "2. Eliminar el tope" << endl;
        cout << "3. Consultar el tope" << endl;
        cout << "4. Esta vacio?" << endl;
        cout << "5. Tamano" << endl;
        cout << "6. HeapSort" << endl;
        cout << "7. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        // por si meten letras
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
            cout << "Opcion invalida" << endl;
            continue;
        }

        if (opcion >= 1 && opcion <= 5) {
            cout << "En cual? (1 = MaxHeap, 2 = MinHeap): ";
            cin >> tipo;
        }

        try {
            switch (opcion) {
                case 1:
                    cout << "Dato: ";
                    cin >> dato;
                    if (tipo == 1) heap.push(dato);
                    else minHeap.push(dato);
                    break;
                case 2:
                    if (tipo == 1) dato = heap.pop();
                    else dato = minHeap.pop();
                    cout << "Se elimino " << dato << endl;
                    break;
                case 3:
                    if (tipo == 1) cout << "Tope: " << heap.top() << endl;
                    else cout << "Tope: " << minHeap.top() << endl;
                    break;
                case 4:
                    if ((tipo == 1 && heap.empty()) || (tipo != 1 && minHeap.empty()))
                        cout << "Si esta vacio" << endl;
                    else
                        cout << "No esta vacio" << endl;
                    break;
                case 5:
                    if (tipo == 1) cout << "Tamano: " << heap.size() << endl;
                    else cout << "Tamano: " << minHeap.size() << endl;
                    break;
                case 6: {
                    int n;
                    cout << "Cuantos numeros? ";
                    cin >> n;
                    vector<int> list;
                    cout << "Escribe los numeros separados por espacio: ";
                    for (int i = 0; i < n; i++) {
                        cin >> dato;
                        list.push_back(dato);
                    }
                    Heap<int> h(list);
                    MinHeap<int> mh(list);

                    vector<int> asc = h.heapSort();
                    vector<int> desc = mh.heapSort();
                    cout << "Ascendente: ";
                    for (int i = 0; i < asc.size(); i++) cout << asc[i] << " ";
                    cout << endl;
                    cout << "Descendente: ";
                    for (int i = 0; i < desc.size(); i++) cout << desc[i] << " ";
                    cout << endl;

                    cout << "Arbol del MaxHeap:" << endl;
                    h.printTree(0, 0);
                    break;
                }
                case 7:
                    cout << "Bye" << endl;
                    break;
                default:
                    cout << "Opcion invalida" << endl;
            }
        } catch (out_of_range &e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
