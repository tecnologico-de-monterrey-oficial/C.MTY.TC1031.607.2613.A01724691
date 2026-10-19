#ifndef REGISTRO_H
#define REGISTRO_H

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct Registro {
    string mes;
    int dia;
    int anio;
    int hora, minuto, segundo;
    string ip;
    string razon;
    long long llave;   // AAAAMMDDHHMMSS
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

int diasDelMes(int mes, int anio) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
    if (mes == 2 && bisiesto) {
        return 29;
    }
    return dias[mes - 1];
}

bool fechaValida(string mesTxt, string diaTxt, string anioTxt, string &motivo) {
    int mes = mesANumero(mesTxt);
    if (mes == 0) {
        motivo = "mes invalido: " + mesTxt;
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
    return true;
}

// la hora debe ser HH:MM:SS
bool horaValida(string hora, string &motivo) {
    motivo = "hora invalida: " + hora;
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

// la IP deben ser 4 numeros de 0 a 255 separados por punto
bool ipValida(string ip, string &motivo) {
    motivo = "IP invalida: " + ip;
    int puntos = 0;
    for (int i = 0; i < (int)ip.size(); i++) {
        if (ip[i] == '.') {
            puntos++;
            ip[i] = ' ';
        }
    }
    if (puntos != 3) {
        return false;
    }
    stringstream ss(ip);
    string parte;
    for (int i = 0; i < 4; i++) {
        ss >> parte;
        if (!esNumero(parte) || parte.size() > 3 || stoi(parte) > 255) {
            return false;
        }
    }
    return true;
}

// Convierte una linea del log en un Registro.
// Si la linea esta mal, regresa false y pone el motivo.
bool leerRegistro(string linea, Registro &r, string &motivo) {
    // quitar el '\r' de los archivos de Windows
    if (linea.size() > 0 && linea[linea.size() - 1] == '\r') {
        linea = linea.substr(0, linea.size() - 1);
    }
    if (linea == "") {
        motivo = "linea vacia";
        return false;
    }

    stringstream ss(linea);
    string diaTxt, anioTxt, horaTxt;
    ss >> r.mes >> diaTxt >> anioTxt >> horaTxt >> r.ip;
    if (ss.fail()) {
        motivo = "faltan datos en la linea";
        return false;
    }
    if (!fechaValida(r.mes, diaTxt, anioTxt, motivo)) return false;
    if (!horaValida(horaTxt, motivo)) return false;
    if (!ipValida(r.ip, motivo)) return false;

    getline(ss, r.razon);
    if (r.razon.size() > 0 && r.razon[0] == ' ') {
        r.razon = r.razon.substr(1);
    }
    if (r.razon == "") {
        motivo = "falta la descripcion";
        return false;
    }

    r.dia = stoi(diaTxt);
    r.anio = stoi(anioTxt);
    r.hora = stoi(horaTxt.substr(0, 2));
    r.minuto = stoi(horaTxt.substr(3, 2));
    r.segundo = stoi(horaTxt.substr(6, 2));

    r.llave = r.anio;
    r.llave = r.llave * 100 + mesANumero(r.mes);
    r.llave = r.llave * 100 + r.dia;
    r.llave = r.llave * 100 + r.hora;
    r.llave = r.llave * 100 + r.minuto;
    r.llave = r.llave * 100 + r.segundo;
    return true;
}

// AAAAMMDD, para comparar solo el dia
int llaveDia(Registro r) {
    return r.llave / 1000000;
}

// Regresa el registro con el mismo formato del archivo original
string aTexto(Registro r) {
    stringstream ss;
    ss << r.mes << " ";
    if (r.dia < 10) ss << "0";
    ss << r.dia << " " << r.anio << " ";
    if (r.hora < 10) ss << "0";
    ss << r.hora << ":";
    if (r.minuto < 10) ss << "0";
    ss << r.minuto << ":";
    if (r.segundo < 10) ss << "0";
    ss << r.segundo << " " << r.ip << " " << r.razon;
    return ss.str();
}

// Para poder hacer cout << registro
ostream& operator<<(ostream &os, Registro r) {
    os << aTexto(r);
    return os;
}

// Para que el Merge Sort sepa comparar dos registros (por fecha y hora)
bool operator<(Registro a, Registro b) {
    return a.llave < b.llave;
}

#endif
