#ifndef IP_H
#define IP_H

#include <iostream>
#include <string>
using namespace std;

// IP guardada como texto y como numero para compararla numericamente.
// 10.14.1.5 -> 10*256^3 + 14*256^2 + 1*256 + 5
struct IP {
    string texto;
    unsigned int valor;
};

bool operator<(const IP &a, const IP &b) {
    return a.valor < b.valor;
}

ostream& operator<<(ostream &os, const IP &ip) {
    os << ip.texto;
    return os;
}

// true si el texto no esta vacio y solo tiene digitos
bool esNumero(string texto) {
    if (texto == "") {
        return false;
    }
    for (int i = 0; i < (int)texto.size(); i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    return true;
}

// La IP deben ser 4 numeros de 0 a 255 separados por punto.
// Si es valida la convierte a numero en "ip".
bool leerIP(string texto, IP &ip, string &motivo) {
    motivo = "IP invalida: \"" + texto + "\"";
    unsigned int valor = 0;
    int octetos = 0;
    string parte = "";
    for (int i = 0; i <= (int)texto.size(); i++) {
        if (i == (int)texto.size() || texto[i] == '.') {
            if (!esNumero(parte) || parte.size() > 3 || stoi(parte) > 255) {
                return false;
            }
            valor = valor * 256 + stoi(parte);
            octetos++;
            parte = "";
        } else {
            parte += texto[i];
        }
    }
    if (octetos != 4) {
        return false;
    }
    ip.texto = texto;
    ip.valor = valor;
    return true;
}

#endif
