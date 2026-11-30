#ifndef REGISTRO_H
#define REGISTRO_H

#include <iostream>
#include <sstream>
#include <string>
#include "IP.h"
#include "LectorJSON.h"
using namespace std;

struct Registro {
    // campos del archivo
    string mes;
    int dia;
    int anio;
    int hora, minuto, segundo;
    IP ip;              // texto + valor numerico
    string mensaje;
    // campo derivado para comparar fechas
    long long llave;    // AAAAMMDDHHMMSS
};

string MESES[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

int mesANumero(string mes) {
    for (int i = 0; i < 12; i++) {
        if (MESES[i] == mes) {
            return i + 1;
        }
    }
    return 0;
}

int diasDelMes(int mes, int anio) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
    if (mes == 2 && bisiesto) {
        return 29;
    }
    return dias[mes - 1];
}

// quita espacios al inicio y al final
string recorta(string s) {
    int i = 0;
    int j = (int)s.size() - 1;
    while (i <= j && (s[i] == ' ' || s[i] == '\t')) i++;
    while (j >= i && (s[j] == ' ' || s[j] == '\t')) j--;
    return s.substr(i, j - i + 1);
}

// la hora debe ser HH:MM:SS
bool horaValida(string hora, string &motivo) {
    motivo = "hora invalida: \"" + hora + "\"";
    if (hora.size() != 8 || hora[2] != ':' || hora[5] != ':') {
        return false;
    }
    string h = hora.substr(0, 2);
    string m = hora.substr(3, 2);
    string s = hora.substr(6, 2);
    if (!esNumero(h) || !esNumero(m) || !esNumero(s)) {
        return false;
    }
    return stoi(h) < 24 && stoi(m) < 60 && stoi(s) < 60;
}

// Revisa que el objeto tenga el campo y lo regresa en "valor"
bool tomarCampo(const ObjetoJSON &obj, string nombre, string &valor, string &motivo) {
    const Campo* c = buscarCampo(obj, nombre);
    if (c == nullptr) {
        motivo = "falta el campo \"" + nombre + "\"";
        return false;
    }
    if (!c->esTexto && c->valor == "null") {
        motivo = "el campo \"" + nombre + "\" es null";
        return false;
    }
    valor = c->valor;
    return true;
}

// Convierte un objeto del JSON en un Registro.
// Si algo esta mal regresa false y pone el motivo.
bool leerRegistro(const ObjetoJSON &obj, Registro &r, string &motivo) {
    if (!obj.sintaxisOk) {
        motivo = "JSON mal escrito: " + obj.error;
        return false;
    }

    string mesTxt, diaTxt, anioTxt, horaTxt, ipTxt, msg;
    if (!tomarCampo(obj, "month", mesTxt, motivo)) return false;
    if (!tomarCampo(obj, "day", diaTxt, motivo)) return false;
    if (!tomarCampo(obj, "year", anioTxt, motivo)) return false;
    if (!tomarCampo(obj, "time", horaTxt, motivo)) return false;
    if (!tomarCampo(obj, "ip", ipTxt, motivo)) return false;
    if (!tomarCampo(obj, "message", msg, motivo)) return false;

    // fecha
    int mes = mesANumero(mesTxt);
    if (mes == 0) {
        motivo = "mes invalido: \"" + mesTxt + "\"";
        return false;
    }
    if (!esNumero(diaTxt) || diaTxt.size() > 2) {
        motivo = "dia invalido: " + diaTxt;
        return false;
    }
    if (!esNumero(anioTxt) || anioTxt.size() != 4) {
        motivo = "anio invalido: " + anioTxt;
        return false;
    }
    int dia = stoi(diaTxt);
    int anio = stoi(anioTxt);
    if (dia < 1 || dia > diasDelMes(mes, anio)) {
        motivo = "el dia " + diaTxt + " no existe en " + mesTxt + " " + anioTxt;
        return false;
    }

    // hora, IP y mensaje
    if (!horaValida(horaTxt, motivo)) return false;
    if (!leerIP(ipTxt, r.ip, motivo)) return false;
    msg = recorta(msg);
    if (msg == "") {
        motivo = "el mensaje esta vacio";
        return false;
    }

    r.mes = mesTxt;
    r.dia = dia;
    r.anio = anio;
    r.hora = stoi(horaTxt.substr(0, 2));
    r.minuto = stoi(horaTxt.substr(3, 2));
    r.segundo = stoi(horaTxt.substr(6, 2));
    r.mensaje = msg;

    r.llave = r.anio;
    r.llave = r.llave * 100 + mes;
    r.llave = r.llave * 100 + r.dia;
    r.llave = r.llave * 100 + r.hora;
    r.llave = r.llave * 100 + r.minuto;
    r.llave = r.llave * 100 + r.segundo;
    return true;
}

// Mismo formato que las evidencias anteriores:
// Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt
string aTexto(const Registro &r) {
    stringstream ss;
    ss << r.mes << " ";
    if (r.dia < 10) ss << "0";
    ss << r.dia << " " << r.anio << " ";
    if (r.hora < 10) ss << "0";
    ss << r.hora << ":";
    if (r.minuto < 10) ss << "0";
    ss << r.minuto << ":";
    if (r.segundo < 10) ss << "0";
    ss << r.segundo << " " << r.ip.texto << " " << r.mensaje;
    return ss.str();
}

ostream& operator<<(ostream &os, const Registro &r) {
    os << aTexto(r);
    return os;
}

// Orden por fecha y hora. Si empatan se desempata por IP y luego por mensaje
// para que el resultado sea siempre el mismo (Heap Sort no es estable).
bool operator<(const Registro &a, const Registro &b) {
    if (a.llave != b.llave) return a.llave < b.llave;
    if (a.ip.valor != b.ip.valor) return a.ip.valor < b.ip.valor;
    return a.mensaje < b.mensaje;
}

#endif
