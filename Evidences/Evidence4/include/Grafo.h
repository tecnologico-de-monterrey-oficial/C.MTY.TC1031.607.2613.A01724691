#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>
#include <queue>
#include "Heap.h"
#include "MergeSort.h"
using namespace std;

// Medios y metricas para Dijkstra
const int TREN = 0;
const int CARRO = 1;
const int POR_KM = 0;
const int POR_MINUTOS = 1;

const long long INFINITO = 1000000000000LL;

string nombreMedio(int medio) {
    return medio == TREN ? "tren" : "carro";
}

// Datos de un medio (tren o carro) en una arista.
// existe = false es la marca de "no hay conexion por este medio".
struct Medio {
    bool existe;
    int minutos;
    int km;

    Medio() : existe(false), minutos(0), km(0) {}
    Medio(int minutos, int km) : existe(true), minutos(minutos), km(km) {}

    long long costo(int metrica) const {
        return metrica == POR_KM ? km : minutos;
    }
};

struct Arista {
    int destino;
    Medio tren;
    Medio carro;

    const Medio &medio(int cual) const {
        return cual == TREN ? tren : carro;
    }
};

// Lo que se mete al min-heap en Dijkstra: (costo acumulado, vertice)
struct Estado {
    long long costo;
    int vertice;
};

bool operator<(const Estado &a, const Estado &b) {
    if (a.costo != b.costo) return a.costo < b.costo;
    return a.vertice < b.vertice;
}

struct ResultadoDijkstra {
    bool hayRuta;
    vector<int> camino;      // vertices de origen a destino
    long long costo;         // en la metrica pedida
    int km;                  // totales del camino por el medio pedido
    int minutos;
    int tramos;
    // contadores
    int push;
    int pop;
    int descartados;         // pops de estados viejos (eliminacion perezosa)
    int relajaciones;        // veces que se mejoro dist[v]
};

// Grafo dirigido con lista de adyacencias.
// Cada vertice guarda su nombre original (para mostrar) y su clave normalizada.
class Grafo {
private:
    vector<string> nombres;
    vector<string> claves;
    vector< vector<Arista> > adj;
    int aristas;

    void dfs(int v, vector<bool> &visitado, vector<int> &orden) const;

public:
    Grafo() : aristas(0) {}

    int agregaVertice(const string &nombre, const string &clave);
    void agregaArista(int origen, const Arista &arista);
    bool existeArista(int origen, int destino) const;

    int numVertices() const { return nombres.size(); }
    int numAristas() const { return aristas; }
    const string &nombre(int v) const { return nombres[v]; }
    const string &clave(int v) const { return claves[v]; }
    const vector<Arista> &vecinos(int v) const { return adj[v]; }

    void ordenaVecinos(const vector<int> &rango);

    vector<int> bfs(int inicio, vector<int> &nivel) const;
    vector<int> dfs(int inicio) const;
    ResultadoDijkstra dijkstra(int origen, int destino, int medio, int metrica) const;
};

int Grafo::agregaVertice(const string &nombre, const string &clave) {
    nombres.push_back(nombre);
    claves.push_back(clave);
    adj.push_back(vector<Arista>());
    return nombres.size() - 1;
}

void Grafo::agregaArista(int origen, const Arista &arista) {
    adj[origen].push_back(arista);
    aristas++;
}

// O(grado de origen)
bool Grafo::existeArista(int origen, int destino) const {
    for (int i = 0; i < (int)adj[origen].size(); i++) {
        if (adj[origen][i].destino == destino) return true;
    }
    return false;
}

// Compara aristas por la posicion alfabetica de su destino
struct PorRango {
    const vector<int> *rango;
    bool operator()(const Arista &a, const Arista &b) const {
        return (*rango)[a.destino] < (*rango)[b.destino];
    }
};

// rango[v] = posicion de v en orden alfabetico. Deja los vecinos de cada
// vertice en ese orden (Merge Sort), asi BFS y DFS los visitan en orden.
void Grafo::ordenaVecinos(const vector<int> &rango) {
    PorRango comp;
    comp.rango = &rango;
    for (int v = 0; v < (int)adj.size(); v++) {
        mergeSort(adj[v], comp);
    }
}

// BFS con cola. Una arista cuenta si existe por tren o por carro (todas las
// aristas guardadas tienen al menos un medio). nivel[v] = -1 si no se alcanzo.
// O(V + E)
vector<int> Grafo::bfs(int inicio, vector<int> &nivel) const {
    vector<int> orden;
    nivel.assign(numVertices(), -1);
    queue<int> cola;
    nivel[inicio] = 0;
    cola.push(inicio);
    while (!cola.empty()) {
        int v = cola.front();
        cola.pop();
        orden.push_back(v);
        for (int i = 0; i < (int)adj[v].size(); i++) {
            int w = adj[v][i].destino;
            if (nivel[w] == -1) {
                nivel[w] = nivel[v] + 1;
                cola.push(w);
            }
        }
    }
    return orden;
}

// DFS recursivo en preorden. O(V + E)
void Grafo::dfs(int v, vector<bool> &visitado, vector<int> &orden) const {
    visitado[v] = true;
    orden.push_back(v);
    for (int i = 0; i < (int)adj[v].size(); i++) {
        int w = adj[v][i].destino;
        if (!visitado[w]) {
            dfs(w, visitado, orden);
        }
    }
}

vector<int> Grafo::dfs(int inicio) const {
    vector<bool> visitado(numVertices(), false);
    vector<int> orden;
    dfs(inicio, visitado, orden);
    return orden;
}

// Dijkstra con min-heap propio y eliminacion perezosa: no hay decrease-key,
// cuando dist[v] mejora se mete otro (costo, v) y los viejos se descartan al
// sacarlos. Solo se usan las aristas que existen por "medio" y el peso es
// km o minutos segun "metrica". O((V + E) log E)
ResultadoDijkstra Grafo::dijkstra(int origen, int destino, int medio, int metrica) const {
    int n = numVertices();
    vector<long long> dist(n, INFINITO);
    vector<int> previo(n, -1);
    Heap<Estado, Menor<Estado> > heap;

    ResultadoDijkstra r;
    r.push = r.pop = r.descartados = r.relajaciones = 0;

    dist[origen] = 0;
    Estado inicial;
    inicial.costo = 0;
    inicial.vertice = origen;
    heap.push(inicial);
    r.push++;

    while (!heap.empty()) {
        Estado actual = heap.top();
        heap.pop();
        r.pop++;
        int v = actual.vertice;
        if (actual.costo > dist[v]) {     // ya habia un camino mejor
            r.descartados++;
            continue;
        }
        for (int i = 0; i < (int)adj[v].size(); i++) {
            const Medio &m = adj[v][i].medio(medio);
            if (!m.existe) continue;
            int w = adj[v][i].destino;
            long long nuevo = dist[v] + m.costo(metrica);
            if (nuevo < dist[w]) {
                dist[w] = nuevo;
                previo[w] = v;
                r.relajaciones++;
                Estado e;
                e.costo = nuevo;
                e.vertice = w;
                heap.push(e);
                r.push++;
            }
        }
    }

    r.hayRuta = dist[destino] < INFINITO;
    r.costo = r.hayRuta ? dist[destino] : -1;
    r.km = r.minutos = r.tramos = 0;
    if (!r.hayRuta) {
        return r;
    }

    // reconstruir el camino al reves con previo[] y voltearlo
    vector<int> alReves;
    for (int v = destino; v != -1; v = previo[v]) {
        alReves.push_back(v);
    }
    for (int i = (int)alReves.size() - 1; i >= 0; i--) {
        r.camino.push_back(alReves[i]);
    }

    // sumar km y minutos de cada tramo
    for (int i = 0; i + 1 < (int)r.camino.size(); i++) {
        int a = r.camino[i];
        int b = r.camino[i + 1];
        for (int k = 0; k < (int)adj[a].size(); k++) {
            if (adj[a][k].destino == b) {
                r.km += adj[a][k].medio(medio).km;
                r.minutos += adj[a][k].medio(medio).minutos;
                break;
            }
        }
        r.tramos++;
    }
    return r;
}

#endif
