#ifndef TablaEncadenamiento_h
#define TablaEncadenamiento_h

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include "Hash.h"
using namespace std;

// Separate chaining: cada casilla es una lista ligada con las matriculas
// que cayeron ahi
class TablaEncadenamiento {
private:
    vector< list<string> > tabla;
    int m;
    int n;
    int tipoHash;
public:
    TablaEncadenamiento(int m, int tipoHash = HASH_MOD);
    int h(string mat) { return hashMatricula(mat, m, tipoHash); }
    bool insertar(string mat, int &comparaciones);
    bool buscar(string mat, int &comparaciones);
    bool eliminar(string mat);
    void rehash(int nuevoM);
    void imprimir(ostream &out);
    void estadisticas(ostream &out);
    int vacias();
    int listaMasLarga();
};

TablaEncadenamiento::TablaEncadenamiento(int m, int tipoHash) {
    this->m = m;
    this->tipoHash = tipoHash;
    n = 0;
    tabla.resize(m);
}

// busca en la lista de su casilla
// cada matricula que comparo cuenta como una comparacion
bool TablaEncadenamiento::buscar(string mat, int &comparaciones) {
    comparaciones = 0;
    list<string> &lista = tabla[h(mat)];
    for (auto it = lista.begin(); it != lista.end(); it++) {
        comparaciones++;
        if (*it == mat) {
            return true;
        }
    }
    return false;
}

// inserta al final de la lista, pero antes reviso que no este repetida
bool TablaEncadenamiento::insertar(string mat, int &comparaciones) {
    if (buscar(mat, comparaciones)) {
        return false;
    }
    tabla[h(mat)].push_back(mat);
    n++;
    return true;
}

// baja: solo quito el nodo de la lista
bool TablaEncadenamiento::eliminar(string mat) {
    list<string> &lista = tabla[h(mat)];
    for (auto it = lista.begin(); it != lista.end(); it++) {
        if (*it == mat) {
            lista.erase(it);
            n--;
            return true;
        }
    }
    return false;
}

// nueva tabla de tamano nuevoM, recorro la vieja de la casilla 0 a la m-1
// y cada lista de principio a fin
void TablaEncadenamiento::rehash(int nuevoM) {
    vector< list<string> > vieja = tabla;
    tabla.clear();
    tabla.resize(nuevoM);
    m = nuevoM;
    n = 0;
    int c;
    for (int i = 0; i < vieja.size(); i++) {
        for (auto it = vieja[i].begin(); it != vieja[i].end(); it++) {
            insertar(*it, c);
        }
    }
}

int TablaEncadenamiento::vacias() {
    int cont = 0;
    for (int i = 0; i < m; i++) {
        if (tabla[i].empty()) cont++;
    }
    return cont;
}

int TablaEncadenamiento::listaMasLarga() {
    int mayor = 0;
    for (int i = 0; i < m; i++) {
        if ((int)tabla[i].size() > mayor) mayor = tabla[i].size();
    }
    return mayor;
}

// [5] A01287373 -> A01572201 -> A00845716
// [7] -
void TablaEncadenamiento::imprimir(ostream &out) {
    for (int i = 0; i < m; i++) {
        out << "[" << i << "] ";
        if (tabla[i].empty()) {
            out << "-";
        } else {
            for (auto it = tabla[i].begin(); it != tabla[i].end(); it++) {
                if (it != tabla[i].begin()) out << " -> ";
                out << *it;
            }
        }
        out << endl;
    }
}

void TablaEncadenamiento::estadisticas(ostream &out) {
    // colisiones: matriculas que cayeron en una casilla donde ya habia alguien
    // (en cada lista todas menos la primera)
    int colisiones = 0;
    // para el promedio busco cada matricula y sumo sus comparaciones
    int totalComp = 0;
    for (int i = 0; i < m; i++) {
        if (tabla[i].size() > 1) colisiones += tabla[i].size() - 1;
        for (auto it = tabla[i].begin(); it != tabla[i].end(); it++) {
            int c;
            buscar(*it, c);
            totalComp += c;
        }
    }
    double promedio = (n > 0) ? (double)totalComp / n : 0;

    out << fixed << setprecision(3);
    out << "n = " << n << ", m = " << m << ", alfa = " << (double)n / m << endl;
    out << "Casillas vacias: " << vacias() << endl;
    out << "Colisiones: " << colisiones << endl;
    out << "Lista mas larga: " << listaMasLarga() << endl;
    out << "Promedio de comparaciones (busqueda exitosa): " << promedio << endl;
    out.unsetf(ios::fixed);
}

#endif /* TablaEncadenamiento_h */
