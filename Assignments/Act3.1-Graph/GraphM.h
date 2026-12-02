#ifndef GraphM_h
#define GraphM_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <climits>
#include <stdexcept>
#include "Edge.h"
using namespace std;

// Dirigido y Ponderado con matriz de adyacencias
// matrix[i][j] = peso del arco de i a j, 0 si no hay arco
// uso vectores en vez de un arreglo de 8x8 para poder agregar y borrar vertices
template <typename T>
class GraphM {
private:
    vector< vector<int> > matrix;
    vector<T> vertices;
    int findVertex(T vertex);
    void DFSRec(int index, vector<bool> &status);
public:
    GraphM() {};
    GraphM(vector<T> vertices, vector< Edge<T> > edges);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void dijkstra(T vertex);
};

// constructor con lista de vertices y lista de arcos
template <typename T>
GraphM<T>::GraphM(vector<T> vertices, vector< Edge<T> > edges) {
    for (int i = 0; i < vertices.size(); i++) {
        addVertex(vertices[i]);
    }
    for (int i = 0; i < edges.size(); i++) {
        addEdge(edges[i]);
    }
}

// encuentra el vertice y regresa la posicion
template <typename T>
int GraphM<T>::findVertex(T vertex) {
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// agrega un vertice: nueva columna en cada renglon y un renglon nuevo
template <typename T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    for (int i = 0; i < matrix.size(); i++) {
        matrix[i].push_back(0);
    }
    matrix.push_back(vector<int>(vertices.size(), 0));
}

// agrega una arista
template <typename T>
void GraphM<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (edge.weight <= 0) {
        throw invalid_argument("El peso tiene que ser mayor a 0");
    }
    matrix[sourceIndex][targetIndex] = edge.weight;
}

// borra el renglon y la columna del vertice
// asi se van tambien todos los arcos que salen o llegan a el
template <typename T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vertices.erase(vertices.begin() + index);
    matrix.erase(matrix.begin() + index);
    for (int i = 0; i < matrix.size(); i++) {
        matrix[i].erase(matrix[i].begin() + index);
    }
}

template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (matrix[sourceIndex][targetIndex] == 0) {
        throw invalid_argument("El arco no existe");
    }
    matrix[sourceIndex][targetIndex] = 0;
}

template <typename T>
void GraphM<T>::BFS(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vector<bool> status(vertices.size(), false);
    queue<int> q;
    q.push(index);
    status[index] = true;
    while (!q.empty()) {
        index = q.front();
        q.pop();
        cout << vertices[index] << " ";
        // los vecinos son las columnas del renglon que no son 0
        for (int j = 0; j < vertices.size(); j++) {
            if (matrix[index][j] != 0 && !status[j]) {
                q.push(j);
                status[j] = true;
            }
        }
    }
    cout << endl;
}

template <typename T>
void GraphM<T>::DFSRec(int index, vector<bool> &status) {
    status[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < vertices.size(); j++) {
        if (matrix[index][j] != 0 && !status[j]) {
            DFSRec(j, status);
        }
    }
}

template <typename T>
void GraphM<T>::DFS(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vector<bool> status(vertices.size(), false);
    DFSRec(index, status);
    cout << endl;
}

template <typename T>
void GraphM<T>::dijkstra(T vertex) {
    int start = findVertex(vertex);
    if (start == -1) {
        throw invalid_argument("El vertice no existe");
    }
    int n = vertices.size();
    vector<int> dist(n, INT_MAX);
    vector<int> prev(n, -1);
    vector<bool> visited(n, false);
    dist[start] = 0;

    for (int k = 0; k < n; k++) {
        // el no visitado mas cercano
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (dist[u] == INT_MAX) break;
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (matrix[u][v] != 0 && !visited[v] && dist[u] + matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + matrix[u][v];
                prev[v] = u;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << vertices[i] << ": ";
        if (dist[i] == INT_MAX) {
            cout << "no hay camino" << endl;
            continue;
        }
        // reconstruyo el camino para atras con prev
        vector<int> path;
        for (int at = i; at != -1; at = prev[at]) {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());
        cout << dist[i] << "  (";
        for (int j = 0; j < path.size(); j++) {
            cout << vertices[path[j]];
            if (j < path.size() - 1) cout << " -> ";
        }
        cout << ")" << endl;
    }
}

// imprime la matriz de adyacencia
template <typename T>
void GraphM<T>::print() {
    cout << "\t";
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < vertices.size(); j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

#endif /* GraphM_h */
