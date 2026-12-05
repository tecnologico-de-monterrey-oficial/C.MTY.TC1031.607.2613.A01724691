#ifndef RUTA_H
#define RUTA_H

#include <string>
#include <vector>
#include "Texto.h"
#include "Grafo.h"
using namespace std;

// Un renglon valido del archivo
struct Ruta {
    int linea;           // numero de linea en el archivo (encabezado = 1)
    string origen;       // nombres originales
    string destino;
    Medio tren;
    Medio carro;
};

// Separa por comas conservando los campos vacios: "a,,b" -> ["a", "", "b"]
vector<string> separaCampos(const string &linea) {
    vector<string> campos;
    string actual = "";
    for (int i = 0; i < (int)linea.size(); i++) {
        if (linea[i] == ',') {
            campos.push_back(recorta(actual));
            actual = "";
        } else {
            actual += linea[i];
        }
    }
    campos.push_back(recorta(actual));
    return campos;
}

// Duracion "h:mm": horas = uno o mas digitos (pueden pasar de 24),
// minutos = exactamente dos digitos de 00 a 59
bool leeTiempo(const string &texto, int &minutos) {
    int dosPuntos = texto.find(':');
    if (dosPuntos == (int)string::npos) return false;
    string horas = texto.substr(0, dosPuntos);
    string mins = texto.substr(dosPuntos + 1);
    if (!esNumero(horas) || horas.size() > 6) return false;
    if (!esNumero(mins) || mins.size() != 2) return false;
    int m = stoi(mins);
    if (m > 59) return false;
    minutos = stoi(horas) * 60 + m;
    return true;
}

// Entero positivo (sin signo, sin decimales)
bool leeDistancia(const string &texto, int &km) {
    if (!esNumero(texto) || texto.size() > 9) return false;
    km = stoi(texto);
    return km > 0;
}

// Lee los dos campos de un medio. Si los dos estan vacios el medio no existe.
// Regresa false (con motivo) si los datos estan incompletos o mal escritos.
bool leeMedio(const string &tiempo, const string &distancia, const string &nombre,
              Medio &medio, string &motivo) {
    medio = Medio();
    if (tiempo == "" && distancia == "") {
        return true;                    // no hay conexion por este medio
    }
    if (tiempo == "" || distancia == "") {
        motivo = "datos de " + nombre + " incompletos (tiempo \"" + tiempo +
                 "\", distancia \"" + distancia + "\")";
        return false;
    }
    int min, km;
    if (!leeTiempo(tiempo, min)) {
        motivo = "tiempo de " + nombre + " invalido: \"" + tiempo + "\" (se espera h:mm con minutos 00-59)";
        return false;
    }
    if (!leeDistancia(distancia, km)) {
        motivo = "distancia de " + nombre + " invalida: \"" + distancia + "\" (se espera un entero positivo)";
        return false;
    }
    medio = Medio(min, km);
    return true;
}

// Revisa un renglon (menos la conexion repetida, que depende de lo ya leido).
bool leeRuta(const string &linea, int numLinea, Ruta &ruta, string &motivo) {
    vector<string> c = separaCampos(linea);
    if (c.size() != 6) {
        motivo = "tiene " + to_string(c.size()) + " campos (se esperan 6)";
        return false;
    }
    if (c[0] == "" || c[1] == "") {
        motivo = string("ciudad de ") + (c[0] == "" ? "origen" : "destino") + " vacia";
        return false;
    }
    if (normaliza(c[0]) == normaliza(c[1])) {
        motivo = "origen y destino son la misma ciudad (" + c[0] + ")";
        return false;
    }
    if (!leeMedio(c[2], c[3], "tren", ruta.tren, motivo)) return false;
    if (!leeMedio(c[4], c[5], "carro", ruta.carro, motivo)) return false;
    if (!ruta.tren.existe && !ruta.carro.existe) {
        motivo = "no tiene datos de tren ni de carro";
        return false;
    }
    ruta.linea = numLinea;
    ruta.origen = c[0];
    ruta.destino = c[1];
    return true;
}

#endif
