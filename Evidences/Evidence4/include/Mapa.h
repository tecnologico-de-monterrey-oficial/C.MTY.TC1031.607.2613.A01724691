#ifndef MAPA_H
#define MAPA_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Texto.h"
#include "TablaHash.h"
#include "Grafo.h"
#include "Ruta.h"
#include "MergeSort.h"
using namespace std;

// Orden alfabetico de ciudades: por nombre normalizado y, si empatan,
// por nombre original
struct PorNombre {
    const Grafo *grafo;
    bool operator()(int a, int b) const {
        const string &ca = grafo->clave(a);
        const string &cb = grafo->clave(b);
        if (ca != cb) return ca < cb;
        return grafo->nombre(a) < grafo->nombre(b);
    }
};

// Todo lo que sale de leer el archivo
struct Mapa {
    vector<Ruta> rutas;       // renglones validos
    TablaHash tabla;          // clave normalizada -> indice del vertice
    Grafo grafo;
    int leidos;               // renglones de datos (sin el encabezado)
    int descartados;

    Mapa(int tipoHash = HASH_POLINOMIAL) : tabla(tipoHash), leidos(0), descartados(0) {}

    // Indice de la ciudad (lo crea si no existe)
    int vertice(const string &nombre) {
        string clave = normaliza(nombre);
        int v = tabla.search(clave);
        if (v == -1) {
            v = grafo.agregaVertice(nombre, clave);
            tabla.insert(clave, v);
        }
        return v;
    }

    // Indice de la ciudad o -1 si no existe (acepta malaga, MALAGA, Málaga)
    int busca(const string &nombre, int &comparaciones) const {
        return tabla.search(normaliza(nombre), comparaciones);
    }

    int busca(const string &nombre) const {
        int c;
        return busca(nombre, c);
    }

    // Ciudades en orden alfabetico con Merge Sort
    vector<int> ordenAlfabetico(long long &comparaciones) const {
        vector<int> orden;
        for (int v = 0; v < grafo.numVertices(); v++) orden.push_back(v);
        PorNombre comp;
        comp.grafo = &grafo;
        comparaciones = mergeSort(orden, comp);
        return orden;
    }

    vector<int> ordenAlfabetico() const {
        long long c;
        return ordenAlfabetico(c);
    }
};

// Lee el archivo, valida cada renglon y construye el grafo.
// Los descartados se escriben en "reporte" con su linea y motivo.
// Al final deja los vecinos de cada ciudad en orden alfabetico.
bool cargaMapa(const string &archivo, Mapa &mapa, ostream &reporte) {
    ifstream entrada(archivo.c_str(), ios::binary);
    if (!entrada) {
        return false;
    }
    string linea;
    int numLinea = 0;
    while (getline(entrada, linea)) {
        numLinea++;
        if (numLinea == 1) {
            continue;                    // encabezado
        }
        if (!linea.empty() && linea[linea.size() - 1] == '\r') {
            linea.erase(linea.size() - 1);
        }
        mapa.leidos++;

        Ruta ruta;
        string motivo;
        bool valida = leeRuta(linea, numLinea, ruta, motivo);
        if (valida) {
            // conexion repetida: solo puede estarlo si las dos ciudades ya existen
            int a = mapa.busca(ruta.origen);
            int b = mapa.busca(ruta.destino);
            if (a != -1 && b != -1 && mapa.grafo.existeArista(a, b)) {
                motivo = "conexion repetida " + mapa.grafo.nombre(a) + " -> " +
                         mapa.grafo.nombre(b) + " (se conserva la primera)";
                valida = false;
            }
        }
        if (!valida) {
            mapa.descartados++;
            reporte << "  Linea " << numLinea << ": " << motivo << endl;
            reporte << "      \"" << linea << "\"" << endl;
            continue;
        }

        mapa.rutas.push_back(ruta);
        int origen = mapa.vertice(ruta.origen);
        Arista arista;
        arista.destino = mapa.vertice(ruta.destino);
        arista.tren = ruta.tren;
        arista.carro = ruta.carro;
        mapa.grafo.agregaArista(origen, arista);
    }

    // rango[v] = posicion alfabetica de v
    vector<int> orden = mapa.ordenAlfabetico();
    vector<int> rango(orden.size());
    for (int i = 0; i < (int)orden.size(); i++) {
        rango[orden[i]] = i;
    }
    mapa.grafo.ordenaVecinos(rango);
    return true;
}

#endif
