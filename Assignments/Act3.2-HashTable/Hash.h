#ifndef Hash_h
#define Hash_h

#include <string>
using namespace std;

// tipos de funcion hash que se pueden usar en las tablas
const int HASH_MOD = 0;    // numero de la matricula mod m
const int HASH_POLI = 1;   // polinomial base 31 con la A
const int HASH_MIA = 2;    // la mia (multiplicativa)

// "A01287044" -> 1287044
long long numeroMatricula(string mat) {
    return stoll(mat.substr(1));
}

// h(k) = numero mod m
int hashMod(string mat, int m) {
    return numeroMatricula(mat) % m;
}

// polinomial base 31 sobre todos los caracteres (incluida la A)
// h = (((c0 * 31 + c1) * 31 + c2) ...) mod m
// saco el mod en cada paso para que no se desborde
int hashPoli(string mat, int m) {
    long long h = 0;
    for (int i = 0; i < mat.size(); i++) {
        h = (h * 31 + mat[i]) % m;
    }
    return h;
}

// la mia: parto el numero en dos pedazos
//   prefijo = todo menos los ultimos 3 digitos (A01287044 -> 1287)
//   final   = los ultimos 3 digitos              (A01287044 -> 44)
// y los combino con pesos primos distintos: (prefijo * 13 + final * 7) mod m
// muchas matriculas comparten prefijo (A0128..., A0084...), asi el prefijo
// mueve todo el grupo a otra zona y el final las reparte dentro del grupo
int hashMia(string mat, int m) {
    long long k = numeroMatricula(mat);
    long long prefijo = k / 1000;
    long long final = k % 1000;
    return (prefijo * 13 + final * 7) % m;
}

int hashMatricula(string mat, int m, int tipo) {
    if (tipo == HASH_POLI) return hashPoli(mat, m);
    if (tipo == HASH_MIA) return hashMia(mat, m);
    return hashMod(mat, m);
}

#endif /* Hash_h */
