#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

#include "Hash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

ofstream fEnc, fSon;

// lo de encadenamiento va a pantalla y a encadenamiento.out,
// lo de sondeo va a pantalla y a sondeo.out
void escribir(ostringstream &enc, ostringstream &son) {
    cout << enc.str() << son.str();
    fEnc << enc.str();
    fSon << son.str();
}

void titulo(string t) {
    string linea = "\n==================== " + t + " ====================\n";
    cout << linea;
    fEnc << linea;
    fSon << linea;
}

// lee las matriculas del csv en el orden del archivo
vector<string> leerCSV(string archivo) {
    vector<string> mats;
    ifstream f(archivo);
    if (!f.is_open()) {
        cout << "No se pudo abrir " << archivo << endl;
        return mats;
    }
    string linea;
    while (getline(f, linea)) {
        // limpio \r, espacios, BOM, etc. (solo dejo la A y digitos)
        string mat = "";
        for (int i = 0; i < linea.size(); i++) {
            if (linea[i] == 'A' || (linea[i] >= '0' && linea[i] <= '9')) {
                mat += linea[i];
            }
        }
        if (mat.size() == 9 && mat[0] == 'A') {
            mats.push_back(mat);
        } else if (mat.size() > 0) {
            cout << "Linea ignorada: " << linea << endl;
        }
    }
    return mats;
}

// para la tabla del README: cada funcion hash con m = 31 y 67, sin bajas
void compararFunciones(vector<string> &mats) {
    string nombres[3] = {"h(k) = numero mod m", "Polinomial base 31 (con la A)", "La mia (prefijo y final)"};
    int tamanos[2] = {31, 67};
    ofstream f("funciones_hash.out");
    ostringstream out;
    out << "| Funcion | m | Vacias | Lista mas larga | Bloque mas largo |" << endl;
    out << "|---|---|---|---|---|" << endl;
    for (int t = 0; t < 3; t++) {
        for (int k = 0; k < 2; k++) {
            TablaEncadenamiento enc(tamanos[k], t);
            TablaSondeoLineal son(tamanos[k], t);
            int c;
            for (int i = 0; i < mats.size(); i++) {
                enc.insertar(mats[i], c);
                son.insertar(mats[i], c);
            }
            out << "| " << nombres[t] << " | " << tamanos[k] << " | " << enc.vacias()
                << " | " << enc.listaMasLarga() << " | " << son.bloqueMasLargo() << " |" << endl;
        }
    }
    cout << "\n==================== Comparacion de funciones hash ====================" << endl;
    cout << "(vacias = casillas vacias en encadenamiento)" << endl;
    cout << out.str();
    f << out.str();
}

int main() {
    vector<string> mats = leerCSV("Students.csv");
    if (mats.empty()) {
        return 1;
    }
    fEnc.open("encadenamiento.out");
    fSon.open("sondeo.out");

    TablaEncadenamiento enc(31);
    TablaSondeoLineal son(31);
    // copia en modo sin lapidas para comparar en el paso 3
    TablaSondeoLineal sonSin(31, HASH_MOD, true);

    // ---------- Paso 1: cargar ----------
    titulo("Paso 1: cargar Students.csv con m = 31");
    {
        ostringstream e, s;
        int c;
        for (int i = 0; i < mats.size(); i++) {
            if (!enc.insertar(mats[i], c)) e << "Repetida: " << mats[i] << endl;
            if (son.insertar(mats[i], c) < 0) s << "Repetida: " << mats[i] << endl;
            sonSin.insertar(mats[i], c);
        }
        e << "Se leyeron " << mats.size() << " matriculas" << endl;
        e << "\n-- Encadenamiento --" << endl;
        enc.imprimir(e);
        enc.estadisticas(e);
        s << "\n-- Sondeo lineal --" << endl;
        son.imprimir(s);
        son.estadisticas(s);
        escribir(e, s);
    }

    // ---------- Paso 2: bajas ----------
    titulo("Paso 2: bajas");
    {
        ostringstream e, s;
        string bajas[3] = {"A01287161", "A01287044", "A00844802"};
        for (int i = 0; i < 3; i++) {
            e << "Baja " << bajas[i] << ": " << (enc.eliminar(bajas[i]) ? "eliminada" : "no estaba") << endl;
            s << "Baja " << bajas[i] << ": " << (son.eliminar(bajas[i]) ? "eliminada" : "no estaba") << endl;
            sonSin.eliminar(bajas[i]);
        }
        e << "\n-- Encadenamiento --" << endl;
        enc.imprimir(e);
        s << "\n-- Sondeo lineal --" << endl;
        son.imprimir(s);
        s << "\n-- Sondeo lineal SIN lapidas (mismas bajas) --" << endl;
        sonSin.imprimir(s);
        escribir(e, s);
    }

    // ---------- Paso 3: busquedas ----------
    titulo("Paso 3: busquedas");
    {
        ostringstream e, s;
        string buscar[6] = {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"};
        int fallanCon = 0, fallanSin = 0;
        for (int i = 0; i < 6; i++) {
            int c;
            bool ok = enc.buscar(buscar[i], c);
            e << buscar[i] << " (h=" << enc.h(buscar[i]) << "): "
              << (ok ? "encontrada" : "no encontrada") << ", " << c << " comparaciones" << endl;

            int sc, ss;
            int casCon = son.buscar(buscar[i], sc);
            int casSin = sonSin.buscar(buscar[i], ss);
            s << buscar[i] << " (h=" << son.h(buscar[i]) << "): ";
            if (casCon != -1) s << "casilla " << casCon;
            else s << "no encontrada";
            s << ", " << sc << " sondeos   |   sin lapidas: ";
            if (casSin != -1) s << "casilla " << casSin;
            else s << "no encontrada";
            s << ", " << ss << " sondeos" << endl;

            if (casCon == -1) fallanCon++;
            if (casSin == -1) fallanSin++;
        }
        s << "No encontradas con lapidas: " << fallanCon << ", sin lapidas: " << fallanSin << endl;
        escribir(e, s);
    }

    // ---------- Paso 4: altas ----------
    titulo("Paso 4: altas");
    {
        ostringstream e, s;
        string altas[4] = {"A00846007", "A01700026", "A01287161", "A01700009"};
        for (int i = 0; i < 4; i++) {
            int c;
            bool ok = enc.insertar(altas[i], c);
            e << altas[i] << ": " << (ok ? "insertada" : "rechazada (repetida)")
              << ", lista [" << enc.h(altas[i]) << "], " << c << " comparaciones" << endl;

            int sondeos;
            int cas = son.insertar(altas[i], sondeos);
            s << altas[i] << " (h=" << son.h(altas[i]) << "): ";
            if (cas >= 0) s << "insertada en la casilla " << cas;
            else if (cas == -1) s << "rechazada (repetida)";
            else s << "rechazada (tabla llena)";
            s << ", " << sondeos << " sondeos" << endl;
        }
        e << "\n-- Encadenamiento --" << endl;
        enc.imprimir(e);
        s << "\n-- Sondeo lineal --" << endl;
        son.imprimir(s);
        escribir(e, s);
    }

    // ---------- Paso 5: estadisticas ----------
    titulo("Paso 5: estadisticas");
    {
        ostringstream e, s;
        e << "-- Encadenamiento --" << endl;
        enc.estadisticas(e);
        s << "-- Sondeo lineal --" << endl;
        son.estadisticas(s);
        escribir(e, s);
    }

    // ---------- Paso 6: rehash ----------
    titulo("Paso 6: rehash a m = 67");
    {
        ostringstream e, s;
        enc.rehash(67);
        son.rehash(67);
        e << "-- Encadenamiento --" << endl;
        enc.imprimir(e);
        enc.estadisticas(e);
        s << "-- Sondeo lineal --" << endl;
        son.imprimir(s);
        son.estadisticas(s);
        escribir(e, s);
    }

    fEnc.close();
    fSon.close();

    compararFunciones(mats);
    return 0;
}
