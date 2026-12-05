#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include "Texto.h"
#include "TablaHash.h"
#include "Heap.h"
#include "MergeSort.h"
#include "Grafo.h"
#include "Ruta.h"
#include "Mapa.h"
using namespace std;

// Pruebas de cada estructura con datos pequenos cuyo resultado se conoce.
// Cada revision imprime OK o FALLA y al final el total.

int pruebas = 0;
int fallas = 0;

void titulo(const string &texto) {
    cout << endl << "==================================================" << endl;
    cout << texto << endl;
    cout << "==================================================" << endl;
}

void revisa(bool condicion, const string &descripcion) {
    pruebas++;
    if (!condicion) fallas++;
    cout << (condicion ? "  [OK]    " : "  [FALLA] ") << descripcion << endl;
}

template <typename T>
string texto(const vector<T> &v) {
    stringstream s;
    s << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        s << (i > 0 ? ", " : "") << v[i];
    }
    s << "]";
    return s.str();
}

// ----------------------------------------------------------------------

void pruebaTexto() {
    titulo("NORMALIZACION Y FORMATO");
    revisa(LATIN_EXT_A.size() == 128, "la tabla Latin Extended-A tiene 128 letras");
    revisa(normaliza("Málaga") == "malaga", "Málaga -> malaga");
    revisa(normaliza("MÁLAGA") == "malaga", "MÁLAGA -> malaga");
    revisa(normaliza("Östersund") == "ostersund", "Östersund -> ostersund");
    revisa(normaliza("  Santiago   de  Compostela ") == "santiago de compostela",
           "espacios extra -> \"santiago de compostela\"");
    revisa(normaliza("Kraków") == "krakow", "Kraków -> krakow");
    revisa(normaliza("Wrocław") == "wroclaw", "Wrocław -> wroclaw (l con barra)");
    revisa(normaliza("Höfn") == "hofn", "Höfn -> hofn");
    revisa(normaliza(string("M\xE1laga")) == "malaga", "Malaga en Latin-1 (byte 0xE1) -> malaga");
    revisa(anchoVisible("Málaga") == 6, "anchoVisible(\"Málaga\") = 6 (aunque son 7 bytes)");
    revisa(formatoTiempo(125) == "2:05", "formatoTiempo(125) = 2:05");
    revisa(formatoTiempo(1730) == "28:50", "formatoTiempo(1730) = 28:50 (pasa de 24 h)");
}

// ----------------------------------------------------------------------

// Revisa que un renglon se descarte y muestra el motivo
void revisaInvalido(const string &linea, const string &descripcion) {
    Ruta r;
    string motivo;
    bool valido = leeRuta(linea, 2, r, motivo);
    revisa(!valido, descripcion + " -> invalido: " + motivo);
}

void pruebaValidacion() {
    titulo("VALIDACION DE RENGLONES");
    Ruta r;
    string motivo;

    revisa(leeRuta("Barcelona,Madrid,2:45,625,7:11,623", 2, r, motivo) &&
           r.tren.minutos == 165 && r.tren.km == 625 && r.carro.minutos == 431,
           "renglon valido: tren 2:45 = 165 min, 625 km; carro 7:11 = 431 min");
    revisa(leeRuta("Split,Dubrovnik,,,3:05,229", 2, r, motivo) && !r.tren.existe && r.carro.existe,
           "sin tren: tren.existe = false, carro.existe = true");
    revisa(leeRuta("Kiruna,Oslo,30:15,1200,,", 2, r, motivo) && r.tren.minutos == 30 * 60 + 15,
           "horas de mas de 24 (30:15) es valido");

    revisaInvalido("Graz,Vienna,2:35,210", "4 campos");
    revisaInvalido("Turku,,2:10,180,2:00,170", "destino vacio");
    revisaInvalido("Bern,BERN,1:00,10,1:00,10", "Bern -> BERN");
    revisaInvalido("Lyon,Geneva,1:75,150,1:40,151", "1:75");
    revisaInvalido("Lyon,Geneva,1:5,150,1:40,151", "1:5");
    revisaInvalido("Porto,Vigo,2:20,-170,1:45,160", "-170 km");
    revisaInvalido("Porto,Vigo,2:20,0,1:45,160", "0 km");
    revisaInvalido("Porto,Vigo,2:20,,1:45,160", "tren incompleto");
    revisaInvalido("Akureyri,Höfn,,,,", "sin tren ni carro");
}

// ----------------------------------------------------------------------

void pruebaTablaHash() {
    titulo("TABLA HASH (encadenamiento, polinomial base 31)");

    // h("abc") con m = 11: 97 % 11 = 9; (9*31 + 98) % 11 = 3; (3*31 + 99) % 11 = 5
    revisa(hashPolinomial("abc", 11) == 5, "h(\"abc\") con m = 11 es 5 (calculado a mano)");
    revisa(hashPrimerCaracter("abc", 11) == 97 % 11, "primer caracter: h(\"abc\") = 97 mod 11 = 9");
    revisa(primoMayorIgual(22) == 23 && primoMayorIgual(46) == 47 && primoMayorIgual(94) == 97,
           "primoMayorIgual: 22 -> 23, 46 -> 47, 94 -> 97");

    TablaHash t;
    revisa(t.getM() == 11 && t.getN() == 0, "tabla nueva: m = 11, n = 0");

    // n = 9: 9/11 = 0.82 > 0.75 -> rehash a 23
    // n = 18: 18/23 = 0.78 > 0.75 -> rehash a 47
    vector<int> mDespues;
    for (int i = 0; i < 20; i++) {
        t.insert("ciudad" + to_string(i), i);
        mDespues.push_back(t.getM());
    }
    cout << "  m despues de cada insercion: " << texto(mDespues) << endl;
    revisa(mDespues[7] == 11 && mDespues[8] == 23, "el primer rehash ocurre al insertar la 9a clave (11 -> 23)");
    revisa(mDespues[16] == 23 && mDespues[17] == 47, "el segundo rehash ocurre en la 18a clave (23 -> 47)");
    revisa(t.getRehashes() == 2 && t.getN() == 20, "n = 20, 2 rehashes");

    revisa(!t.insert("ciudad5", 99), "insertar una clave repetida regresa false");
    revisa(t.getN() == 20, "y no cambia n");

    bool todas = true;
    for (int i = 0; i < 20; i++) {
        int c;
        if (t.search("ciudad" + to_string(i), c) != i || c < 1) todas = false;
    }
    revisa(todas, "despues de los rehash todas las claves se encuentran con su valor");

    int c;
    int encontrado = t.search("no-existe", c);
    revisa(encontrado == -1, "buscar una clave que no esta regresa -1 (" +
           to_string(c) + " comparaciones)");

    EstadisticasHash e = t.estadisticas();
    int ocupadas = e.m - e.vacias;
    revisa(e.listaMasLarga >= 1 && ocupadas <= e.n, "estadisticas consistentes: vacias = " +
           to_string(e.vacias) + ", lista mas larga = " + to_string(e.listaMasLarga));
    t.imprimeEstadisticas(cout);
}

// ----------------------------------------------------------------------

void pruebaMergeSort() {
    titulo("MERGE SORT");
    vector<int> v;
    int datos[] = {5, 2, 9, 1, 5, 6, 0, 3};
    for (int i = 0; i < 8; i++) v.push_back(datos[i]);
    Menor<int> menor;
    long long comps = mergeSort(v, menor);
    cout << "  " << texto(v) << "  (" << comps << " comparaciones)" << endl;
    int esperado[] = {0, 1, 2, 3, 5, 5, 6, 9};
    bool ok = true;
    for (int i = 0; i < 8; i++) if (v[i] != esperado[i]) ok = false;
    revisa(ok, "ordena [5,2,9,1,5,6,0,3] -> [0,1,2,3,5,5,6,9]");
    revisa(comps <= 8 * 3, "comparaciones <= n log2 n = 24");

    vector<int> vacio;
    revisa(mergeSort(vacio, menor) == 0 && vacio.empty(), "vector vacio: 0 comparaciones");
}

// ----------------------------------------------------------------------

void pruebaMinHeap() {
    titulo("MIN-HEAP (Heap<Estado, Menor<Estado>>, Evidencia 3)");
    Heap<Estado, Menor<Estado> > heap;
    long long costos[] = {50, 10, 40, 10, 30};
    int vertices[] = {0, 3, 1, 2, 4};
    for (int i = 0; i < 5; i++) {
        Estado e;
        e.costo = costos[i];
        e.vertice = vertices[i];
        heap.push(e);
    }
    vector<string> salida;
    while (!heap.empty()) {
        salida.push_back("(" + to_string(heap.top().costo) + "," + to_string(heap.top().vertice) + ")");
        heap.pop();
    }
    cout << "  salen: " << texto(salida) << endl;
    revisa(salida[0] == "(10,2)" && salida[1] == "(10,3)" && salida[4] == "(50,0)",
           "sale el menor costo; en empate el vertice menor");
}

// ----------------------------------------------------------------------
// Grafo hecho a mano (A=0, B=1, C=2, D=3, E=4, F=5)
//
//   arista   tren (min, km)   carro (min, km)
//   A -> B     60, 100           90,  90
//   A -> C     30, 200          120, 150
//   A -> D     30, 500             -
//   B -> A       -               90,  90
//   B -> D     60, 100           60,  80
//   C -> D     30, 150             -
//   D -> E       -               30,  40
//   F -> A     10,  10           10,  10      (F no se alcanza desde A)
//
// Tren A->D:  mas corta  A-B-D  200 km (120 min)
//             mas rapida A-D     30 min (500 km)   -> son diferentes
// Tren A->E:  no hay ruta (D->E solo en carro)
// Carro A->E: A-B-D-E  210 km, 180 min (la unica)
// ----------------------------------------------------------------------

Arista arista(int destino, Medio tren, Medio carro) {
    Arista a;
    a.destino = destino;
    a.tren = tren;
    a.carro = carro;
    return a;
}

Grafo grafoChico() {
    Grafo g;
    string nombres[] = {"A", "B", "C", "D", "E", "F"};
    for (int i = 0; i < 6; i++) g.agregaVertice(nombres[i], normaliza(nombres[i]));
    // se agregan desordenados a proposito para probar ordenaVecinos
    g.agregaArista(0, arista(3, Medio(30, 500), Medio()));
    g.agregaArista(0, arista(2, Medio(30, 200), Medio(120, 150)));
    g.agregaArista(0, arista(1, Medio(60, 100), Medio(90, 90)));
    g.agregaArista(1, arista(3, Medio(60, 100), Medio(60, 80)));
    g.agregaArista(1, arista(0, Medio(), Medio(90, 90)));
    g.agregaArista(2, arista(3, Medio(30, 150), Medio()));
    g.agregaArista(3, arista(4, Medio(), Medio(30, 40)));
    g.agregaArista(5, arista(0, Medio(10, 10), Medio(10, 10)));
    vector<int> rango;
    for (int i = 0; i < 6; i++) rango.push_back(i);   // A..F ya estan en orden
    g.ordenaVecinos(rango);
    return g;
}

string nombres(const Grafo &g, const vector<int> &camino) {
    string r = "";
    for (int i = 0; i < (int)camino.size(); i++) r += g.nombre(camino[i]);
    return r;
}

void pruebaGrafo() {
    titulo("GRAFO: lista de adyacencias, BFS y DFS");
    Grafo g = grafoChico();
    revisa(g.numVertices() == 6 && g.numAristas() == 8, "6 vertices y 8 aristas");
    revisa(g.vecinos(0)[0].destino == 1 && g.vecinos(0)[2].destino == 3,
           "vecinos de A ordenados: B, C, D");
    revisa(g.existeArista(1, 0) && !g.existeArista(4, 3), "dirigido: B->A existe, E->D no");

    vector<int> nivel;
    vector<int> bfs = g.bfs(0, nivel);
    cout << "  BFS desde A: " << nombres(g, bfs) << "  niveles " << texto(nivel) << endl;
    revisa(nombres(g, bfs) == "ABCDE", "BFS desde A = A B C D E");
    revisa(nivel[0] == 0 && nivel[1] == 1 && nivel[3] == 1 && nivel[4] == 2 && nivel[5] == -1,
           "niveles: A0 B1 C1 D1 E2, F no alcanzable (-1)");

    vector<int> dfs = g.dfs(0);
    cout << "  DFS desde A: " << nombres(g, dfs) << endl;
    revisa(nombres(g, dfs) == "ABDEC", "DFS (preorden) desde A = A B D E C");
    revisa(nombres(g, g.dfs(4)) == "E", "DFS desde E (sin salidas) = E");
}

void pruebaDijkstra() {
    titulo("DIJKSTRA (min-heap propio, eliminacion perezosa)");
    Grafo g = grafoChico();

    ResultadoDijkstra r = g.dijkstra(0, 3, TREN, POR_KM);
    cout << "  Tren km A->D: " << nombres(g, r.camino) << " " << r.km << " km " << formatoTiempo(r.minutos)
         << "  push " << r.push << " pop " << r.pop << " descartados " << r.descartados
         << " relajaciones " << r.relajaciones << endl;
    revisa(r.hayRuta && nombres(g, r.camino) == "ABD" && r.km == 200 && r.minutos == 120 && r.tramos == 2,
           "tren, mas corta A->D = A-B-D, 200 km, 2:00, 2 tramos");
    // push: A, B, C, D(500), D(200) = 5. El D(500) se saca despues y se descarta.
    revisa(r.push == 5 && r.pop == 5 && r.descartados == 1 && r.relajaciones == 4,
           "contadores: push 5, pop 5, descartados 1, relajaciones 4");

    r = g.dijkstra(0, 3, TREN, POR_MINUTOS);
    cout << "  Tren min A->D: " << nombres(g, r.camino) << " " << r.km << " km " << formatoTiempo(r.minutos)
         << "  push " << r.push << " pop " << r.pop << " descartados " << r.descartados
         << " relajaciones " << r.relajaciones << endl;
    revisa(nombres(g, r.camino) == "AD" && r.km == 500 && r.minutos == 30,
           "tren, mas rapida A->D = A-D, 500 km, 0:30 (diferente de la mas corta)");
    revisa(r.push == 4 && r.pop == 4 && r.descartados == 0 && r.relajaciones == 3,
           "contadores: push 4, pop 4, descartados 0, relajaciones 3");

    r = g.dijkstra(0, 4, TREN, POR_KM);
    revisa(!r.hayRuta && r.camino.empty(), "tren A->E: no hay ruta (D->E solo existe en carro)");

    r = g.dijkstra(0, 4, CARRO, POR_KM);
    revisa(nombres(g, r.camino) == "ABDE" && r.km == 210 && r.minutos == 180 && r.tramos == 3,
           "carro, mas corta A->E = A-B-D-E, 210 km, 3:00, 3 tramos");
    ResultadoDijkstra r2 = g.dijkstra(0, 4, CARRO, POR_MINUTOS);
    revisa(r2.camino == r.camino, "carro, mas rapida A->E es la misma ruta");

    r = g.dijkstra(0, 5, CARRO, POR_KM);
    revisa(!r.hayRuta, "A->F: no hay ruta por ningun medio (F solo tiene salida)");
}

// ----------------------------------------------------------------------
// B.3 Experimento: misma tabla, dos funciones hash
// ----------------------------------------------------------------------

void experimentoHash() {
    titulo("B.3 EXPERIMENTO: polinomial vs. primer caracter");
    string rutas[] = {"data/EuropeCities2026.csv", "../data/EuropeCities2026.csv", "EuropeCities2026.csv"};
    Mapa poli(HASH_POLINOMIAL);
    Mapa primera(HASH_PRIMER_CARACTER);
    stringstream basura;
    bool ok = false;
    for (int i = 0; i < 3 && !ok; i++) {
        ok = cargaMapa(rutas[i], poli, basura);
        if (ok) cargaMapa(rutas[i], primera, basura);
    }
    if (!ok) {
        cout << "  No se encontro data/EuropeCities2026.csv; se omite el experimento." << endl;
        return;
    }

    cout << "  Ciudades: " << poli.grafo.numVertices() << " (mismo rehash: m = 11, alfa > 0.75 -> primo >= 2m)"
         << endl << endl;
    EstadisticasHash a = poli.tabla.estadisticas();
    EstadisticasHash b = primera.tabla.estadisticas();
    cout << "  " << izquierda("", 34) << izquierda("Polinomial", 14) << "Primer caracter" << endl;
    cout << fixed << setprecision(3);
    cout << "  " << izquierda("m final", 34) << izquierda(to_string(a.m), 14) << b.m << endl;
    cout << "  " << izquierda("alfa", 34) << setw(5) << a.alfa << "         " << b.alfa << endl;
    cout << "  " << izquierda("casillas vacias", 34) << izquierda(to_string(a.vacias), 14) << b.vacias << endl;
    cout << "  " << izquierda("lista mas larga", 34) << izquierda(to_string(a.listaMasLarga), 14)
         << b.listaMasLarga << endl;
    cout << "  " << izquierda("rehashes", 34) << izquierda(to_string(a.rehashes), 14) << b.rehashes << endl;
    cout << "  " << izquierda("comparaciones prom. (exitosa)", 34) << setw(5) << poli.tabla.promedioExitosa()
         << "         " << primera.tabla.promedioExitosa() << endl;
    cout.unsetf(ios::fixed);

    // Cuantas ciudades empiezan con cada letra (eso es lo que separa la segunda funcion)
    int porLetra[26] = {0};
    for (int v = 0; v < primera.grafo.numVertices(); v++) {
        char c = primera.grafo.clave(v)[0];
        if (c >= 'a' && c <= 'z') porLetra[c - 'a']++;
    }
    int mayor = 0, letras = 0;
    for (int i = 0; i < 26; i++) {
        if (porLetra[i] > porLetra[mayor]) mayor = i;
        if (porLetra[i] > 0) letras++;
    }
    cout << endl << "  Letras iniciales distintas: " << letras << "; la mas comun es '" << (char)('a' + mayor)
         << "' con " << porLetra[mayor] << " ciudades." << endl;
    cout << "  Con 'primer caracter' a lo mas se usan " << letras << " casillas sin importar m." << endl;

    revisa(a.n == b.n && a.m == b.m, "las dos tablas tienen el mismo n y el mismo m (mismo rehash)");
    revisa(b.listaMasLarga == porLetra[mayor], "lista mas larga (primer caracter) = ciudades con la letra mas comun");
    revisa(a.listaMasLarga < b.listaMasLarga, "la polinomial tiene listas mas cortas");
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    pruebaTexto();
    pruebaValidacion();
    pruebaTablaHash();
    pruebaMergeSort();
    pruebaMinHeap();
    pruebaGrafo();
    pruebaDijkstra();
    experimentoHash();

    cout << endl << "==================================================" << endl;
    cout << "Pruebas: " << pruebas << "   OK: " << pruebas - fallas << "   FALLAS: " << fallas << endl;
    return fallas == 0 ? 0 : 1;
}
