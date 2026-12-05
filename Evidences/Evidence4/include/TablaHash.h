#ifndef TABLAHASH_H
#define TABLAHASH_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
using namespace std;

// Funciones hash disponibles
const int HASH_POLINOMIAL = 0;       // polinomial base 31 (Horner)
const int HASH_PRIMER_CARACTER = 1;  // codigo del primer caracter mod m (experimento B.3)

// Lo que se guarda en cada nodo de la lista: clave normalizada -> indice del vertice
struct ParHash {
    string clave;
    int valor;
};

struct EstadisticasHash {
    int m;
    int n;
    double alfa;
    int vacias;
    int listaMasLarga;
    int rehashes;
};

bool esPrimo(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

// Primer primo >= x
int primoMayorIgual(int x) {
    while (!esPrimo(x)) x++;
    return x;
}

// h(k) = (((k0 * 31 + k1) * 31 + k2) ...) mod m, sacando el mod en cada paso
int hashPolinomial(const string &clave, int m) {
    long long h = 0;
    for (int i = 0; i < (int)clave.size(); i++) {
        h = (h * 31 + (unsigned char)clave[i]) % m;
    }
    return h;
}

// h(k) = codigo del primer caracter mod m
int hashPrimerCaracter(const string &clave, int m) {
    if (clave == "") return 0;
    return (unsigned char)clave[0] % m;
}

// Tabla hash con encadenamiento (cada casilla es una list<ParHash>).
// m inicial = 11. Despues de cada insercion, si alfa = n/m > 0.75 se hace
// rehash al primer primo >= 2m.
class TablaHash {
private:
    vector< list<ParHash> > tabla;
    int m;
    int n;
    int rehashes;
    int tipo;

    void rehash();

public:
    TablaHash(int tipo = HASH_POLINOMIAL, int mInicial = 11);

    int h(const string &clave) const;
    bool insert(const string &clave, int valor);
    int search(const string &clave, int &comparaciones) const;
    int search(const string &clave) const;

    int getM() const { return m; }
    int getN() const { return n; }
    int getRehashes() const { return rehashes; }
    EstadisticasHash estadisticas() const;
    double promedioExitosa() const;
    void imprimeEstadisticas(ostream &out) const;
};

TablaHash::TablaHash(int tipo, int mInicial) {
    this->tipo = tipo;
    m = mInicial;
    n = 0;
    rehashes = 0;
    tabla.resize(m);
}

int TablaHash::h(const string &clave) const {
    if (tipo == HASH_PRIMER_CARACTER) {
        return hashPrimerCaracter(clave, m);
    }
    return hashPolinomial(clave, m);
}

// Regresa el valor guardado con la clave o -1 si no esta.
// comparaciones = claves de la lista que se compararon. O(1 + alfa) promedio
int TablaHash::search(const string &clave, int &comparaciones) const {
    comparaciones = 0;
    const list<ParHash> &lista = tabla[h(clave)];
    for (list<ParHash>::const_iterator it = lista.begin(); it != lista.end(); it++) {
        comparaciones++;
        if (it->clave == clave) {
            return it->valor;
        }
    }
    return -1;
}

int TablaHash::search(const string &clave) const {
    int c;
    return search(clave, c);
}

// Inserta al final de su lista. Regresa false si la clave ya estaba.
bool TablaHash::insert(const string &clave, int valor) {
    if (search(clave) != -1) {
        return false;
    }
    ParHash par;
    par.clave = clave;
    par.valor = valor;
    tabla[h(clave)].push_back(par);
    n++;
    if ((double)n / m > 0.75) {
        rehash();
    }
    return true;
}

// Nueva tabla con m = primer primo >= 2m. Se recorre la vieja de la casilla 0
// a la m-1 y cada lista de principio a fin. O(n + m)
void TablaHash::rehash() {
    vector< list<ParHash> > vieja;
    vieja.swap(tabla);
    m = primoMayorIgual(2 * m);
    tabla.resize(m);
    for (int i = 0; i < (int)vieja.size(); i++) {
        for (list<ParHash>::iterator it = vieja[i].begin(); it != vieja[i].end(); it++) {
            tabla[h(it->clave)].push_back(*it);
        }
    }
    rehashes++;
}

EstadisticasHash TablaHash::estadisticas() const {
    EstadisticasHash e;
    e.m = m;
    e.n = n;
    e.alfa = (double)n / m;
    e.vacias = 0;
    e.listaMasLarga = 0;
    e.rehashes = rehashes;
    for (int i = 0; i < m; i++) {
        if (tabla[i].empty()) e.vacias++;
        if ((int)tabla[i].size() > e.listaMasLarga) e.listaMasLarga = tabla[i].size();
    }
    return e;
}

// Promedio de comparaciones de una busqueda exitosa: se busca cada clave
// guardada y se promedian sus comparaciones
double TablaHash::promedioExitosa() const {
    if (n == 0) return 0;
    long long total = 0;
    for (int i = 0; i < m; i++) {
        for (list<ParHash>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); it++) {
            int c;
            search(it->clave, c);
            total += c;
        }
    }
    return (double)total / n;
}

void TablaHash::imprimeEstadisticas(ostream &out) const {
    EstadisticasHash e = estadisticas();
    out << "Tabla hash (" << (tipo == HASH_POLINOMIAL ? "polinomial base 31" : "primer caracter")
        << ", encadenamiento)" << endl;
    out << "  m (casillas)          : " << e.m << endl;
    out << "  n (ciudades)          : " << e.n << endl;
    out << "  alfa = n/m            : " << fixed << setprecision(3) << e.alfa << endl;
    out.unsetf(ios::fixed);
    out << "  casillas vacias       : " << e.vacias << endl;
    out << "  lista mas larga       : " << e.listaMasLarga << endl;
    out << "  rehashes              : " << e.rehashes << endl;
}

#endif
