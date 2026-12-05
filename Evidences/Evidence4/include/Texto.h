#ifndef TEXTO_H
#define TEXTO_H

#include <string>
using namespace std;

// Utilidades de texto: recortar, normalizar nombres (minusculas y sin
// acentos), medir el ancho visible de un texto UTF-8 y dar formato h:mm.

bool esBlanco(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Quita los blancos del inicio y del final
string recorta(const string &texto) {
    int ini = 0;
    int fin = (int)texto.size() - 1;
    while (ini <= fin && esBlanco(texto[ini])) ini++;
    while (fin >= ini && esBlanco(texto[fin])) fin--;
    return texto.substr(ini, fin - ini + 1);
}

// Letra base (en minusculas) de un caracter Latin-1 entre 0xC0 y 0xFF.
// Ej. 0xE1 (a con acento) -> "a", 0xD6 (O con dieresis) -> "o"
string baseLatin1(int codigo) {
    static const char* tabla[64] = {
        "a", "a", "a", "a", "a", "a", "ae", "c",    // C0 - C7
        "e", "e", "e", "e", "i", "i", "i", "i",     // C8 - CF
        "d", "n", "o", "o", "o", "o", "o", "",      // D0 - D7 (D7 = signo por)
        "o", "u", "u", "u", "u", "y", "th", "ss",   // D8 - DF
        "a", "a", "a", "a", "a", "a", "ae", "c",    // E0 - E7
        "e", "e", "e", "e", "i", "i", "i", "i",     // E8 - EF
        "d", "n", "o", "o", "o", "o", "o", "",      // F0 - F7 (F7 = signo entre)
        "o", "u", "u", "u", "u", "y", "th", "y"     // F8 - FF
    };
    return tabla[codigo - 0xC0];
}

// Letra base de U+0100 a U+017F (Latin Extended-A: l con barra, s con acento,
// c con caron, z con punto...), una letra por codigo. 128 letras.
const string LATIN_EXT_A = string("AaAaAa") + "CcCcCcCc" + "DdDd" + "EeEeEeEeEe" +
                           "GgGgGgGg" + "HhHh" + "IiIiIiIiIi" + "Jj" + "Jj" + "Kkk" +
                           "LlLlLlLlLl" + "NnNnNnn" + "Nn" + "OoOoOo" + "Oo" +
                           "RrRrRr" + "SsSsSsSs" + "TtTtTt" + "UuUuUuUuUuUu" +
                           "Ww" + "YyY" + "ZzZzZz" + "s";

char minuscula(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 'a';
    }
    return c;
}

bool esContinuacion(unsigned char c) {
    return (c & 0xC0) == 0x80;    // 10xxxxxx
}

// Clave normalizada: sin blancos al inicio/final, un solo espacio entre
// palabras, minusculas y sin acentos.
//   "Málaga" -> "malaga", "ÖSTERSUND" -> "ostersund"
// El texto viene en UTF-8. Si llega un byte suelto >= 0xC0 (consola de Windows
// en Latin-1) tambien se convierte.
string normaliza(const string &texto) {
    string s = recorta(texto);
    string r = "";
    int n = s.size();
    for (int i = 0; i < n; i++) {
        unsigned char c = s[i];

        if (c < 0x80) {                        // ASCII
            if (esBlanco(c)) {
                if (r != "" && r[r.size() - 1] != ' ') r += ' ';
            } else {
                r += minuscula(c);
            }
            continue;
        }

        // UTF-8 de 2 bytes: 110xxxxx 10xxxxxx
        if (c >= 0xC2 && c <= 0xDF && i + 1 < n && esContinuacion(s[i + 1])) {
            int codigo = ((c & 0x1F) << 6) | ((unsigned char)s[i + 1] & 0x3F);
            i++;
            if (codigo >= 0xC0 && codigo <= 0xFF) {
                r += baseLatin1(codigo);
            } else if (codigo >= 0x100 && codigo <= 0x17F) {
                r += minuscula(LATIN_EXT_A[codigo - 0x100]);
            } else if (codigo == 0xA0) {       // espacio no separable
                if (r != "" && r[r.size() - 1] != ' ') r += ' ';
            }
            // otros simbolos (0x80 - 0xBF) se ignoran
            continue;
        }

        // UTF-8 de 3 o 4 bytes: se copia tal cual
        int extra = (c >= 0xF0 && c <= 0xF4) ? 3 : (c >= 0xE0 && c <= 0xEF) ? 2 : 0;
        if (extra > 0 && i + extra < n) {
            bool valido = true;
            for (int k = 1; k <= extra; k++) {
                if (!esContinuacion(s[i + k])) valido = false;
            }
            if (valido) {
                r += s.substr(i, extra + 1);
                i += extra;
                continue;
            }
        }

        // byte suelto: se interpreta como Latin-1
        if (c >= 0xC0) {
            r += baseLatin1(c);
        }
    }
    if (r != "" && r[r.size() - 1] == ' ') {
        r.erase(r.size() - 1);
    }
    return r;
}

// Caracteres que se ven en pantalla (no cuenta los bytes de continuacion
// UTF-8). "Málaga" ocupa 7 bytes pero se ve de 6.
int anchoVisible(const string &texto) {
    int ancho = 0;
    for (int i = 0; i < (int)texto.size(); i++) {
        if (!esContinuacion(texto[i])) ancho++;
    }
    return ancho;
}

// Rellena con espacios a la derecha hasta "ancho" caracteres visibles
string izquierda(const string &texto, int ancho) {
    string r = texto;
    for (int i = anchoVisible(texto); i < ancho; i++) r += ' ';
    return r;
}

// Rellena con espacios a la izquierda (para numeros)
string derecha(const string &texto, int ancho) {
    string r = "";
    for (int i = anchoVisible(texto); i < ancho; i++) r += ' ';
    return r + texto;
}

// 125 minutos -> "2:05"
string formatoTiempo(long long minutos) {
    long long h = minutos / 60;
    long long m = minutos % 60;
    return to_string(h) + ":" + (m < 10 ? "0" : "") + to_string(m);
}

// true si no esta vacio y solo tiene digitos
bool esNumero(const string &texto) {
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

#endif
