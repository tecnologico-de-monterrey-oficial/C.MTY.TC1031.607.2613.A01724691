#ifndef TablaSondeoLineal_h
#define TablaSondeoLineal_h

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "Hash.h"
using namespace std;

enum Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    string mat;
    Estado estado;
    Casilla() : mat(""), estado(VACIA) {};
};

// Open addressing con sondeo lineal: si mi casilla esta ocupada
// pruebo h, h+1, h+2 ... (mod m)
class TablaSondeoLineal {
private:
    vector<Casilla> tabla;
    int m;
    int n;
    int tipoHash;
    bool sinLapidas;   // modo de prueba: eliminar deja la casilla VACIA
public:
    TablaSondeoLineal(int m, int tipoHash = HASH_MOD, bool sinLapidas = false);
    int h(string mat) { return hashMatricula(mat, m, tipoHash); }
    int insertar(string mat, int &sondeos);
    int buscar(string mat, int &sondeos);
    bool eliminar(string mat);
    void rehash(int nuevoM);
    void imprimir(ostream &out);
    void estadisticas(ostream &out);
    int vacias();
    int bloqueMasLargo();
    int borradas();
};

TablaSondeoLineal::TablaSondeoLineal(int m, int tipoHash, bool sinLapidas) {
    this->m = m;
    this->tipoHash = tipoHash;
    this->sinLapidas = sinLapidas;
    n = 0;
    tabla.resize(m);
}

// regresa la casilla donde esta o -1 si no esta
// cuenta cada casilla que reviso, incluida la VACIA donde me detengo
// las BORRADAS no me detienen, me las salto
int TablaSondeoLineal::buscar(string mat, int &sondeos) {
    sondeos = 0;
    int i = h(mat);
    while (sondeos < m) {
        sondeos++;
        if (tabla[i].estado == VACIA) {
            return -1;
        }
        if (tabla[i].estado == OCUPADA && tabla[i].mat == mat) {
            return i;
        }
        i = (i + 1) % m;
    }
    // le di la vuelta completa a la tabla
    return -1;
}

// regresa la casilla donde quedo, -1 si ya estaba, -2 si la tabla esta llena
// me acuerdo de la primera BORRADA para reusarla, pero sigo hasta una VACIA
// para confirmar que no este repetida. Si me quedara en la primera BORRADA,
// la matricula podria estar mas adelante y quedaria duplicada.
int TablaSondeoLineal::insertar(string mat, int &sondeos) {
    sondeos = 0;
    int i = h(mat);
    int primeraBorrada = -1;
    int destino = -1;
    while (sondeos < m) {
        sondeos++;
        if (tabla[i].estado == VACIA) {
            destino = i;
            break;
        }
        if (tabla[i].estado == OCUPADA && tabla[i].mat == mat) {
            return -1;  // repetida
        }
        if (tabla[i].estado == BORRADA && primeraBorrada == -1) {
            primeraBorrada = i;
        }
        i = (i + 1) % m;
    }
    if (primeraBorrada != -1) {
        destino = primeraBorrada;
    }
    if (destino == -1) {
        return -2;  // llena
    }
    tabla[destino].mat = mat;
    tabla[destino].estado = OCUPADA;
    n++;
    return destino;
}

// baja: la marco como BORRADA (lapida) para no romper las cadenas de sondeo
// en modo sinLapidas la dejo VACIA para ver que pasa
bool TablaSondeoLineal::eliminar(string mat) {
    int s;
    int i = buscar(mat, s);
    if (i == -1) {
        return false;
    }
    tabla[i].estado = sinLapidas ? VACIA : BORRADA;
    if (sinLapidas) tabla[i].mat = "";
    n--;
    return true;
}

// nueva tabla de tamano nuevoM, reinserto de la casilla 0 a la m-1
// las lapidas no se copian
void TablaSondeoLineal::rehash(int nuevoM) {
    vector<Casilla> vieja = tabla;
    tabla.clear();
    tabla.resize(nuevoM);
    m = nuevoM;
    n = 0;
    int s;
    for (int i = 0; i < vieja.size(); i++) {
        if (vieja[i].estado == OCUPADA) {
            insertar(vieja[i].mat, s);
        }
    }
}

int TablaSondeoLineal::vacias() {
    int cont = 0;
    for (int i = 0; i < m; i++) {
        if (tabla[i].estado == VACIA) cont++;
    }
    return cont;
}

int TablaSondeoLineal::borradas() {
    int cont = 0;
    for (int i = 0; i < m; i++) {
        if (tabla[i].estado == BORRADA) cont++;
    }
    return cont;
}

// bloque mas largo de casillas seguidas OCUPADAS o BORRADAS
// la tabla es circular, asi que empiezo a contar desde una VACIA
int TablaSondeoLineal::bloqueMasLargo() {
    int inicio = -1;
    for (int i = 0; i < m; i++) {
        if (tabla[i].estado == VACIA) {
            inicio = i;
            break;
        }
    }
    if (inicio == -1) return m;  // no hay ninguna vacia, todo es un bloque

    int mayor = 0, actual = 0;
    for (int k = 1; k <= m; k++) {
        int i = (inicio + k) % m;
        if (tabla[i].estado == VACIA) {
            actual = 0;
        } else {
            actual++;
            if (actual > mayor) mayor = actual;
        }
    }
    return mayor;
}

// [9] A00845219 (h=4)
// [10] BORRADA
// [0] VACIA
void TablaSondeoLineal::imprimir(ostream &out) {
    for (int i = 0; i < m; i++) {
        out << "[" << i << "] ";
        if (tabla[i].estado == OCUPADA) {
            out << tabla[i].mat << " (h=" << h(tabla[i].mat) << ")";
        } else if (tabla[i].estado == BORRADA) {
            out << "BORRADA";
        } else {
            out << "VACIA";
        }
        out << endl;
    }
}

void TablaSondeoLineal::estadisticas(ostream &out) {
    // colisiones: matriculas que no quedaron en su casilla h
    int colisiones = 0;
    int totalSondeos = 0;
    for (int i = 0; i < m; i++) {
        if (tabla[i].estado == OCUPADA) {
            if (h(tabla[i].mat) != i) colisiones++;
            int s;
            buscar(tabla[i].mat, s);
            totalSondeos += s;
        }
    }
    double promedio = (n > 0) ? (double)totalSondeos / n : 0;

    out << fixed << setprecision(3);
    out << "n = " << n << ", m = " << m << ", alfa = " << (double)n / m << endl;
    out << "Casillas vacias: " << vacias() << endl;
    out << "Colisiones: " << colisiones << endl;
    out << "Bloque mas largo: " << bloqueMasLargo() << endl;
    out << "Casillas BORRADAS: " << borradas() << endl;
    out << "Promedio de sondeos (busqueda exitosa): " << promedio << endl;
    out.unsetf(ios::fixed);
}

#endif /* TablaSondeoLineal_h */
