#ifndef LECTORJSON_H
#define LECTORJSON_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Lector sencillo para un archivo JSON con la forma:
//   [ {"llave": valor, ...}, {...}, ... ]
// Los valores pueden ser texto ("...") o un numero / true / false / null.
// No usa map: los campos de cada objeto se guardan en un vector.

struct Campo {
    string nombre;
    string valor;
    bool esTexto;       // true si venia entre comillas
};

struct ObjetoJSON {
    int posicion;       // numero de objeto dentro del arreglo (1, 2, 3...)
    int linea;          // linea del archivo donde empieza
    vector<Campo> campos;
    bool sintaxisOk;
    string error;
};

// Espacio, tabulador o salto de linea (incluye el '\r' de Windows)
bool esBlanco(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Busca un campo por nombre. Regresa nullptr si no existe.
const Campo* buscarCampo(const ObjetoJSON &obj, string nombre) {
    for (int i = 0; i < (int)obj.campos.size(); i++) {
        if (obj.campos[i].nombre == nombre) {
            return &obj.campos[i];
        }
    }
    return nullptr;
}

class LectorJSON {
private:
    string texto;
    int pos;
    int linea;

    bool fin() { return pos >= (int)texto.size(); }

    void saltaEspacios() {
        while (!fin() && esBlanco(texto[pos])) {
            if (texto[pos] == '\n') linea++;
            pos++;
        }
    }

    // Lee "....". pos debe estar en la comilla inicial.
    bool leerTexto(string &salida, string &error) {
        salida = "";
        pos++;  // comilla inicial
        while (!fin() && texto[pos] != '"') {
            char c = texto[pos];
            if (c == '\n') {
                error = "texto sin cerrar";
                return false;
            }
            if (c == '\\') {
                pos++;
                if (fin()) break;
                char e = texto[pos];
                if (e == 'n') salida += '\n';
                else if (e == 't') salida += '\t';
                else if (e == 'r') salida += '\r';
                else if (e == 'u') {           // \uXXXX se deja tal cual
                    salida += "\\u";
                }
                else salida += e;              // \" \\ \/
            } else {
                salida += c;
            }
            pos++;
        }
        if (fin()) {
            error = "texto sin cerrar";
            return false;
        }
        pos++;  // comilla final
        return true;
    }

    // Lee un valor que no es texto: numero, true, false o null
    bool leerSimple(string &salida, string &error) {
        salida = "";
        while (!fin() && texto[pos] != ',' && texto[pos] != '}' && texto[pos] != ']' &&
               !esBlanco(texto[pos])) {
            salida += texto[pos];
            pos++;
        }
        if (salida == "") {
            error = "falta un valor";
            return false;
        }
        return true;
    }

    // Lee { "a": 1, "b": "x" }. pos debe estar en '{'.
    bool leerObjeto(ObjetoJSON &obj) {
        pos++;  // '{'
        saltaEspacios();
        if (!fin() && texto[pos] == '}') {
            pos++;
            return true;
        }
        while (true) {
            saltaEspacios();
            if (fin() || texto[pos] != '"') {
                obj.error = "se esperaba el nombre de un campo";
                return false;
            }
            Campo campo;
            if (!leerTexto(campo.nombre, obj.error)) return false;

            saltaEspacios();
            if (fin() || texto[pos] != ':') {
                obj.error = "falta ':' despues de \"" + campo.nombre + "\"";
                return false;
            }
            pos++;
            saltaEspacios();

            if (!fin() && texto[pos] == '"') {
                campo.esTexto = true;
                if (!leerTexto(campo.valor, obj.error)) return false;
            } else {
                campo.esTexto = false;
                if (!leerSimple(campo.valor, obj.error)) return false;
            }
            obj.campos.push_back(campo);

            saltaEspacios();
            if (fin()) {
                obj.error = "objeto sin cerrar";
                return false;
            }
            if (texto[pos] == ',') {
                pos++;
            } else if (texto[pos] == '}') {
                pos++;
                return true;
            } else {
                obj.error = "falta ',' o '}' despues de \"" + campo.nombre + "\"";
                return false;
            }
        }
    }

    // Si un objeto viene mal escrito, se salta hasta su '}' para seguir con el siguiente
    void recuperar() {
        while (!fin() && texto[pos] != '}') {
            if (texto[pos] == '\n') linea++;
            pos++;
        }
        if (!fin()) pos++;
    }

public:
    // Lee todo el archivo. Regresa false si no se pudo abrir o no es un arreglo.
    bool leer(string archivo, vector<ObjetoJSON> &objetos, string &error) {
        ifstream entrada(archivo, ios::binary);
        if (!entrada.is_open()) {
            error = "no se pudo abrir " + archivo;
            return false;
        }
        stringstream ss;
        ss << entrada.rdbuf();
        texto = ss.str();
        pos = 0;
        linea = 1;

        saltaEspacios();
        if (fin() || texto[pos] != '[') {
            error = "el archivo no empieza con '['";
            return false;
        }
        pos++;

        int posicion = 0;
        while (true) {
            saltaEspacios();
            if (fin()) {
                error = "falta ']' al final del archivo";
                return true;   // lo que se leyo se conserva
            }
            if (texto[pos] == ']') {
                return true;
            }
            if (texto[pos] == ',') {
                pos++;
                continue;
            }

            ObjetoJSON obj;
            obj.posicion = ++posicion;
            obj.linea = linea;
            if (texto[pos] != '{') {
                obj.sintaxisOk = false;
                obj.error = "se esperaba '{'";
                recuperar();
            } else {
                obj.sintaxisOk = leerObjeto(obj);
                if (!obj.sintaxisOk) recuperar();
            }
            objetos.push_back(obj);
        }
    }
};

#endif
