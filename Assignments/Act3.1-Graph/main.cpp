#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "Edge.h"
#include "Graph.h"
#include "GraphM.h"

// como los grafos son dirigidos, para una calle de doble sentido
// meto el arco de ida y el de regreso
void addUndirected(vector< Edge<string> > &edges, string a, string b, int weight) {
    edges.push_back(Edge<string>(a, b, weight));
    edges.push_back(Edge<string>(b, a, weight));
}

// lee una linea completa (para nombres con espacio como "San Pedro")
string leer(string mensaje) {
    string s;
    cout << mensaje;
    cin >> ws;
    getline(cin, s);
    return s;
}

int main() {

    // grafo de ejemplo: zonas de Monterrey y minutos entre ellas
    vector<string> vertices = {"Aeropuerto", "Valle", "Centro", "Tec",
                               "Cumbres", "San Pedro", "Escobedo", "Fundidora"};
    vector< Edge<string> > edges;
    addUndirected(edges, "Aeropuerto", "Centro", 32);
    addUndirected(edges, "Aeropuerto", "Fundidora", 25);
    addUndirected(edges, "Aeropuerto", "Escobedo", 30);
    addUndirected(edges, "Valle", "Centro", 17);
    addUndirected(edges, "Valle", "Tec", 14);
    addUndirected(edges, "Valle", "San Pedro", 6);
    addUndirected(edges, "Centro", "Tec", 38);
    addUndirected(edges, "Centro", "Fundidora", 10);
    addUndirected(edges, "Centro", "Escobedo", 25);
    addUndirected(edges, "Centro", "Cumbres", 22);
    addUndirected(edges, "Cumbres", "Escobedo", 20);
    addUndirected(edges, "Cumbres", "San Pedro", 25);
    addUndirected(edges, "Tec", "Fundidora", 15);

    // los dos grafos empiezan igual, y todo lo del menu se le hace a los dos
    Graph<string> graph(vertices, edges);
    GraphM<string> graphM(vertices, edges);

    int opcion = -1;
    while (opcion != 0) {
        cout << "\n----- GRAFOS -----" << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arco" << endl;
        cout << "3. Borrar vertice" << endl;
        cout << "4. Borrar arco" << endl;
        cout << "5. Imprimir" << endl;
        cout << "6. BFS" << endl;
        cout << "7. DFS" << endl;
        cout << "8. Dijkstra" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
            cout << "Opcion invalida" << endl;
            continue;
        }

        try {
            if (opcion == 1) {
                string v = leer("Vertice: ");
                graph.addVertex(v);
                graphM.addVertex(v);
                cout << "Listo" << endl;

            } else if (opcion == 2 || opcion == 4) {
                Edge<string> e;
                e.source = leer("Origen: ");
                e.target = leer("Destino: ");
                if (opcion == 2) {
                    cout << "Peso: ";
                    cin >> e.weight;
                }
                string doble = leer("Doble sentido? (s/n): ");
                Edge<string> vuelta(e.target, e.source, e.weight);

                if (opcion == 2) {
                    graph.addEdge(e);
                    graphM.addEdge(e);
                    if (doble == "s") {
                        graph.addEdge(vuelta);
                        graphM.addEdge(vuelta);
                    }
                } else {
                    graph.removeEdge(e);
                    graphM.removeEdge(e);
                    if (doble == "s") {
                        graph.removeEdge(vuelta);
                        graphM.removeEdge(vuelta);
                    }
                }
                cout << "Listo" << endl;

            } else if (opcion == 3) {
                string v = leer("Vertice a borrar: ");
                graph.removeVertex(v);
                graphM.removeVertex(v);
                cout << "Listo" << endl;

            } else if (opcion == 5) {
                cout << "\nLista de adyacencias:" << endl;
                graph.print();
                cout << "\nMatriz de adyacencias:" << endl;
                graphM.print();

            } else if (opcion >= 6 && opcion <= 8) {
                string v = leer("Vertice inicial: ");
                if (opcion == 6) {
                    cout << "BFS lista:  ";
                    graph.BFS(v);
                    cout << "BFS matriz: ";
                    graphM.BFS(v);
                } else if (opcion == 7) {
                    cout << "DFS lista:  ";
                    graph.DFS(v);
                    cout << "DFS matriz: ";
                    graphM.DFS(v);
                } else {
                    cout << "\nDijkstra (lista):" << endl;
                    graph.dijkstra(v);
                    cout << "\nDijkstra (matriz):" << endl;
                    graphM.dijkstra(v);
                }

            } else if (opcion != 0) {
                cout << "Opcion invalida" << endl;
            }
        } catch (invalid_argument &e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    cout << "Bye" << endl;
    return 0;
}
