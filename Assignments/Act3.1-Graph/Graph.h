#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <climits>
#include <stdexcept>
#include "Edge.h"
using namespace std;

// Grafo dirigido y ponderado con lista de adyacencias
template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector< vector< Edge<T> > > adjList;
    int findVertex(T vertex);
    void DFSRec(int index, vector<bool> &status);
public:
    Graph() {};
    Graph(vector<T> vertices, vector< Edge<T> > edges);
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
Graph<T>::Graph(vector<T> vertices, vector< Edge<T> > edges) {
    for (int i = 0; i < vertices.size(); i++) {
        addVertex(vertices[i]);
    }
    for (int i = 0; i < edges.size(); i++) {
        addEdge(edges[i]);
    }
}

template <typename T>
int Graph<T>::findVertex(T vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector< Edge<T> >());
    } else {
        throw invalid_argument("El vertice ya existe");
    }
}

template <typename T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    if (edge.weight <= 0) {
        throw invalid_argument("El peso tiene que ser mayor a 0");
    }

    // si ya existia el arco solo le cambio el peso
    for (int i = 0; i < adjList[sourceIndex].size(); i++) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex][i].weight = edge.weight;
            return;
        }
    }
    adjList[sourceIndex].push_back(edge);
}

// borra el vertice y todos los arcos donde aparece
template <typename T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    // quito el vertice y su lista (los arcos que salen de el)
    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);

    // quito los arcos que llegan a el en las demas listas
    for (int i = 0; i < adjList.size(); i++) {
        int j = 0;
        while (j < adjList[i].size()) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);
            } else {
                j++;
            }
        }
    }
}

template <typename T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    if (sourceIndex == -1 || findVertex(edge.target) == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    for (int i = 0; i < adjList[sourceIndex].size(); i++) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + i);
            return;
        }
    }
    throw invalid_argument("El arco no existe");
}

template <typename T>
void Graph<T>::BFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    q.push(index);
    status[index] = true;
    while (!q.empty()) {
        index = q.front();
        cout << vertices[index] << " ";
        q.pop();
        for (auto neighbor : adjList[index]) {
            int neighborIndex = findVertex(neighbor.target);
            if (!status[neighborIndex]) {
                q.push(neighborIndex);
                status[neighborIndex] = true;
            }
        }
    }
    cout << endl;
}

// DFS recursivo: visito y luego me voy lo mas profundo posible por cada vecino
template <typename T>
void Graph<T>::DFSRec(int index, vector<bool> &status) {
    status[index] = true;
    cout << vertices[index] << " ";
    for (auto neighbor : adjList[index]) {
        int neighborIndex = findVertex(neighbor.target);
        if (!status[neighborIndex]) {
            DFSRec(neighborIndex, status);
        }
    }
}

template <typename T>
void Graph<T>::DFS(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vector<bool> status(vertices.size(), false);
    DFSRec(index, status);
    cout << endl;
}

// Dijkstra: distancia mas corta del vertice inicial a todos los demas
template <typename T>
void Graph<T>::dijkstra(T vertex) {
    int start = findVertex(vertex);
    if (start == -1) {
        throw invalid_argument("El vertice no existe");
    }
    int n = vertices.size();
    vector<int> dist(n, INT_MAX);
    vector<int> prev(n, -1);     // de donde llegue a cada vertice
    vector<bool> visited(n, false);
    dist[start] = 0;

    for (int k = 0; k < n; k++) {
        // busco el no visitado con menor distancia
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        // los que quedan no se pueden alcanzar
        if (dist[u] == INT_MAX) break;
        visited[u] = true;

        // relajo los vecinos de u
        for (auto neighbor : adjList[u]) {
            int v = findVertex(neighbor.target);
            if (!visited[v] && dist[u] + neighbor.weight < dist[v]) {
                dist[v] = dist[u] + neighbor.weight;
                prev[v] = u;
            }
        }
    }

    // imprimo la distancia y el camino a cada vertice
    for (int i = 0; i < n; i++) {
        cout << vertices[i] << ": ";
        if (dist[i] == INT_MAX) {
            cout << "no hay camino" << endl;
            continue;
        }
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

template <typename T>
void Graph<T>::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

#endif /* Graph_h */
