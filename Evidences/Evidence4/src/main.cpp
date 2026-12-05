#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include "Texto.h"
#include "TablaHash.h"
#include "Grafo.h"
#include "Ruta.h"
#include "Mapa.h"
#include "MergeSort.h"
using namespace std;

// Evidencia 4 - Rutas entre ciudades de Europa
// Tabla hash (ciudades) + grafo dirigido (lista de adyacencias) + BFS/DFS
// + Dijkstra con min-heap propio.

Mapa mapa;
string archivoDatos;

// ----------------------------------------------------------------------
// Entrada
// ----------------------------------------------------------------------

// Lee un renglon completo. Regresa false si se acabo la entrada (Ctrl+Z / Ctrl+D)
bool leeLinea(const string &mensaje, string &linea) {
    cout << mensaje;
    if (!getline(cin, linea)) {
        return false;
    }
    if (!linea.empty() && linea[linea.size() - 1] == '\r') {
        linea.erase(linea.size() - 1);
    }
    return true;
}

// Lee un numero entre min y max; repite hasta que sea valido. -1 si se acabo la entrada
int leeOpcion(const string &mensaje, int min, int max) {
    while (true) {
        string linea;
        if (!leeLinea(mensaje, linea)) {
            return -1;
        }
        linea = recorta(linea);
        if (esNumero(linea) && linea.size() <= 6) {
            int valor = stoi(linea);
            if (valor >= min && valor <= max) {
                return valor;
            }
        }
        if (linea == "") {
            cout << "  No escribiste nada. ";
        } else {
            cout << "  \"" << linea << "\" no es una opcion. ";
        }
        cout << "Escribe un numero del " << min << " al " << max << "." << endl;
    }
}

// Pide una ciudad hasta que exista. Acepta mayusculas, minusculas y sin acentos.
// -1 si se acabo la entrada.
int pideCiudad(const string &mensaje) {
    while (true) {
        string texto;
        if (!leeLinea(mensaje, texto)) {
            return -1;
        }
        if (normaliza(texto) == "") {
            cout << "  No escribiste ninguna ciudad. Intenta de nuevo." << endl;
            continue;
        }
        int comparaciones;
        int v = mapa.busca(texto, comparaciones);
        if (v == -1) {
            cout << "  La ciudad \"" << recorta(texto) << "\" no existe en el grafo"
                 << " (clave buscada: \"" << normaliza(texto) << "\", "
                 << comparaciones << " comparacion" << (comparaciones == 1 ? "" : "es")
                 << " en la tabla hash). Intenta de nuevo." << endl;
            continue;
        }
        cout << "  -> " << mapa.grafo.nombre(v) << " (" << comparaciones
             << " comparacion" << (comparaciones == 1 ? "" : "es") << " en la tabla hash)" << endl;
        return v;
    }
}

// Pide una prediccion (texto libre). Regresa false si se acabo la entrada.
bool pidePrediccion(const string &pregunta, string &respuesta) {
    if (!leeLinea("  " + pregunta + "\n  > ", respuesta)) {
        return false;
    }
    respuesta = recorta(respuesta);
    if (respuesta == "") respuesta = "(sin prediccion)";
    return true;
}

// ----------------------------------------------------------------------
// Salida
// ----------------------------------------------------------------------

void titulo(const string &texto) {
    cout << endl << "==============================================================" << endl;
    cout << texto << endl;
    cout << "==============================================================" << endl;
}

// Abre out/<nombre>; si no existe la carpeta out/ lo crea en la carpeta actual
bool abreSalida(const string &nombre, ofstream &salida, string &ruta) {
    ruta = "out/" + nombre;
    salida.open(ruta.c_str(), ios::binary);
    if (salida) return true;
    salida.clear();
    ruta = nombre;
    salida.open(ruta.c_str(), ios::binary);
    if (salida) return true;
    cout << "  ERROR: no se pudo crear " << nombre << endl;
    return false;
}

string textoMedio(const string &nombre, const Medio &m) {
    if (!m.existe) {
        return nombre + " -";
    }
    return nombre + " " + formatoTiempo(m.minutos) + " " + to_string(m.km) + " km";
}

string textoCamino(const vector<int> &camino) {
    string r = "";
    for (int i = 0; i < (int)camino.size(); i++) {
        if (i > 0) r += " -> ";
        r += mapa.grafo.nombre(camino[i]);
    }
    return r;
}

// "Faro, Lisboa, Porto" con las ciudades no visitadas en orden alfabetico
string noAlcanzables(const vector<int> &alfabetico, const vector<bool> &visitado) {
    string r = "";
    for (int i = 0; i < (int)alfabetico.size(); i++) {
        if (!visitado[alfabetico[i]]) {
            if (r != "") r += ", ";
            r += mapa.grafo.nombre(alfabetico[i]);
        }
    }
    return r == "" ? "-" : r;
}

// ----------------------------------------------------------------------
// Carga
// ----------------------------------------------------------------------

bool cargar() {
    stringstream reporte;
    if (!cargaMapa(archivoDatos, mapa, reporte)) {
        return false;
    }
    titulo("CARGA DE " + archivoDatos);
    if (mapa.descartados > 0) {
        cout << "Renglones descartados:" << endl << reporte.str();
    }
    cout << endl;
    cout << "Renglones leidos      : " << mapa.leidos << " (sin contar el encabezado)" << endl;
    cout << "Renglones validos     : " << mapa.rutas.size() << endl;
    cout << "Renglones descartados : " << mapa.descartados << endl;
    cout << "Ciudades (vertices)   : " << mapa.grafo.numVertices() << endl;
    cout << "Conexiones (aristas)  : " << mapa.grafo.numAristas() << endl;
    mapa.tabla.imprimeEstadisticas(cout);
    return true;
}

// ----------------------------------------------------------------------
// 1. Ciudades en orden alfabetico
// ----------------------------------------------------------------------

// Comparacion directa de los string originales (byte por byte)
struct PorStringOriginal {
    const Grafo *grafo;
    bool operator()(int a, int b) const {
        return grafo->nombre(a) < grafo->nombre(b);
    }
};

int posicionDe(const vector<int> &orden, int v) {
    for (int i = 0; i < (int)orden.size(); i++) {
        if (orden[i] == v) return i + 1;
    }
    return -1;
}

bool opcionAlfabetico() {
    titulo("1. CIUDADES EN ORDEN ALFABETICO");
    int n = mapa.grafo.numVertices();
    cout << "Hay " << n << " ciudades. Antes de ordenar, tu prediccion:" << endl;
    string pMalaga, pOstersund, pString;
    if (!pidePrediccion("En que posicion (1 a " + to_string(n) + ") quedara Malaga?", pMalaga)) return false;
    if (!pidePrediccion("En que posicion quedara Ostersund?", pOstersund)) return false;
    if (!pidePrediccion("Que pasaria si se compararan los string originales (sin normalizar)?", pString)) return false;

    long long comparaciones;
    vector<int> orden = mapa.ordenAlfabetico(comparaciones);

    cout << endl;
    cout << "Algoritmo     : Merge Sort (por nombre normalizado; empate -> nombre original)" << endl;
    cout << "Ciudades      : " << n << endl;
    cout << "Comparaciones : " << comparaciones << endl << endl;

    ofstream salida;
    string ruta;
    bool archivo = abreSalida("output602-1.out", salida, ruta);
    for (int i = 0; i < (int)orden.size(); i++) {
        cout << "  " << setw(3) << i + 1 << ". " << mapa.grafo.nombre(orden[i]) << endl;
        if (archivo) salida << mapa.grafo.nombre(orden[i]) << "\n";
    }

    // Mismo orden pero comparando los string tal cual
    vector<int> crudo;
    for (int v = 0; v < n; v++) crudo.push_back(v);
    PorStringOriginal comp;
    comp.grafo = &mapa.grafo;
    long long compCrudo = mergeSort(crudo, comp);

    int malaga = mapa.busca("malaga");
    int ostersund = mapa.busca("ostersund");
    cout << endl << "Resultado vs. prediccion" << endl;
    cout << "  " << izquierda("Ciudad", 12) << izquierda("Normalizado", 14)
         << izquierda("String original", 18) << "Tu prediccion" << endl;
    if (malaga != -1) {
        cout << "  " << izquierda(mapa.grafo.nombre(malaga), 12)
             << izquierda(to_string(posicionDe(orden, malaga)), 14)
             << izquierda(to_string(posicionDe(crudo, malaga)), 18) << pMalaga << endl;
    }
    if (ostersund != -1) {
        cout << "  " << izquierda(mapa.grafo.nombre(ostersund), 12)
             << izquierda(to_string(posicionDe(orden, ostersund)), 14)
             << izquierda(to_string(posicionDe(crudo, ostersund)), 18) << pOstersund << endl;
    }
    cout << "  (ordenar los string originales tomo " << compCrudo << " comparaciones)" << endl;
    cout << "  Tu prediccion sobre los string originales: " << pString << endl;
    cout << "  Con los string originales se comparan los bytes UTF-8: la letra acentuada" << endl;
    cout << "  empieza con el byte 0xC3, que es mayor que cualquier letra ASCII. Por eso" << endl;
    cout << "  Malaga queda despues de Munich y Ostersund queda al final, despues de Zagreb." << endl;
    cout << "  Ademas 'Z' < 'a', asi que un nombre en minusculas iria despues de todos." << endl;

    if (archivo) cout << endl << "Archivo generado: " << ruta << endl;
    return true;
}

// ----------------------------------------------------------------------
// 2. Lista de adyacencias
// ----------------------------------------------------------------------

void opcionAdyacencias() {
    titulo("2. LISTA DE ADYACENCIAS");
    long long comparaciones;
    vector<int> orden = mapa.ordenAlfabetico(comparaciones);

    ofstream salida;
    string ruta;
    bool archivo = abreSalida("output602-2.out", salida, ruta);
    for (int i = 0; i < (int)orden.size(); i++) {
        int v = orden[i];
        string linea = mapa.grafo.nombre(v) + " ->";
        const vector<Arista> &vecinos = mapa.grafo.vecinos(v);
        if (vecinos.empty()) {
            linea += " -";
        }
        for (int k = 0; k < (int)vecinos.size(); k++) {
            linea += (k == 0 ? " " : ", ");
            linea += mapa.grafo.nombre(vecinos[k].destino) + " (" + textoMedio("tren", vecinos[k].tren) +
                     " | " + textoMedio("carro", vecinos[k].carro) + ")";
        }
        cout << linea << endl;
        if (archivo) salida << linea << "\n";
    }
    cout << endl;
    mapa.tabla.imprimeEstadisticas(cout);
    if (archivo) cout << endl << "Archivo generado: " << ruta << endl;
}

// ----------------------------------------------------------------------
// 3. Recorridos
// ----------------------------------------------------------------------

bool opcionRecorridos() {
    titulo("3. RECORRIDOS DEL GRAFO (BFS y DFS)");
    int inicio = pideCiudad("Ciudad de inicio: ");
    if (inicio == -1) return false;

    long long comparaciones;
    vector<int> alfabetico = mapa.ordenAlfabetico(comparaciones);
    int n = mapa.grafo.numVertices();

    // BFS
    vector<int> nivel;
    vector<int> bfs = mapa.grafo.bfs(inicio, nivel);
    vector<bool> visitado(n, false);
    for (int i = 0; i < (int)bfs.size(); i++) visitado[bfs[i]] = true;
    string faltan = noAlcanzables(alfabetico, visitado);

    cout << endl << "BFS desde " << mapa.grafo.nombre(inicio) << " (" << bfs.size()
         << " de " << n << " ciudades)" << endl;
    cout << "    #  " << izquierda("Ciudad", 26) << "Nivel" << endl;
    ofstream salida;
    string ruta;
    bool archivo = abreSalida("output602-3.out", salida, ruta);
    for (int i = 0; i < (int)bfs.size(); i++) {
        cout << "  " << setw(3) << i + 1 << "  " << izquierda(mapa.grafo.nombre(bfs[i]), 26)
             << nivel[bfs[i]] << endl;
        if (archivo) salida << mapa.grafo.nombre(bfs[i]) << "\n";
    }
    cout << "No alcanzables: " << faltan << endl;
    if (archivo) {
        salida << "No alcanzables: " << faltan << "\n";
        salida.close();
        cout << "Archivo generado: " << ruta << endl;
    }

    // DFS
    vector<int> dfs = mapa.grafo.dfs(inicio);
    visitado.assign(n, false);
    for (int i = 0; i < (int)dfs.size(); i++) visitado[dfs[i]] = true;
    faltan = noAlcanzables(alfabetico, visitado);

    cout << endl << "DFS (preorden) desde " << mapa.grafo.nombre(inicio) << " ("
         << dfs.size() << " de " << n << " ciudades)" << endl;
    cout << "    #  Ciudad" << endl;
    ofstream salida2;
    archivo = abreSalida("output602-4.out", salida2, ruta);
    for (int i = 0; i < (int)dfs.size(); i++) {
        cout << "  " << setw(3) << i + 1 << "  " << mapa.grafo.nombre(dfs[i]) << endl;
        if (archivo) salida2 << mapa.grafo.nombre(dfs[i]) << "\n";
    }
    cout << "No alcanzables: " << faltan << endl;
    if (archivo) {
        salida2 << "No alcanzables: " << faltan << "\n";
        cout << "Archivo generado: " << ruta << endl;
    }
    return true;
}

// ----------------------------------------------------------------------
// 4. Rutas entre dos ciudades
// ----------------------------------------------------------------------

string nombreMetrica(int metrica) {
    return metrica == POR_KM ? "mas corta (km)" : "mas rapida (tiempo)";
}

void imprimeCaso(const ResultadoDijkstra &r, int medio, int metrica, int origen, int destino) {
    cout << endl << "[" << (medio == TREN ? "Tren" : "Carro") << " | " << nombreMetrica(metrica) << "]" << endl;
    if (!r.hayRuta) {
        cout << "  No hay ruta en " << nombreMedio(medio) << " de " << mapa.grafo.nombre(origen)
             << " a " << mapa.grafo.nombre(destino) << endl;
    } else {
        cout << "  Ruta      : " << textoCamino(r.camino) << endl;
        cout << "  Distancia : " << r.km << " km" << endl;
        cout << "  Tiempo    : " << formatoTiempo(r.minutos) << " h" << endl;
        cout << "  Tramos    : " << r.tramos << endl;
    }
    cout << "  Dijkstra  : push " << r.push << ", pop " << r.pop << ", pop descartados "
         << r.descartados << ", relajaciones " << r.relajaciones << endl;
}

string celda(const ResultadoDijkstra &r) {
    if (!r.hayRuta) return "sin ruta";
    return to_string(r.km) + " km, " + formatoTiempo(r.minutos) + " h, " + to_string(r.tramos) +
           (r.tramos == 1 ? " tramo" : " tramos");
}

bool opcionRutas() {
    titulo("4. RUTAS ENTRE DOS CIUDADES");
    int origen = pideCiudad("Ciudad de origen : ");
    if (origen == -1) return false;
    int destino;
    while (true) {
        destino = pideCiudad("Ciudad de destino: ");
        if (destino == -1) return false;
        if (destino != origen) break;
        cout << "  El origen y el destino son la misma ciudad (" << mapa.grafo.nombre(origen)
             << "). Elige otro destino." << endl;
    }
    string nomO = mapa.grafo.nombre(origen);
    string nomD = mapa.grafo.nombre(destino);

    cout << endl << "Antes de calcular, tu prediccion:" << endl;
    string pMisma, pMedio;
    if (!pidePrediccion("La ruta mas corta y la mas rapida seran la misma?", pMisma)) return false;
    if (!pidePrediccion("Sera mas rapido el tren o el carro?", pMedio)) return false;

    // r[medio][metrica]
    ResultadoDijkstra r[2][2];
    for (int medio = TREN; medio <= CARRO; medio++) {
        for (int metrica = POR_KM; metrica <= POR_MINUTOS; metrica++) {
            r[medio][metrica] = mapa.grafo.dijkstra(origen, destino, medio, metrica);
            imprimeCaso(r[medio][metrica], medio, metrica, origen, destino);
        }
    }

    // Resumen
    cout << endl << "Resumen " << nomO << " -> " << nomD << endl;
    cout << "  " << izquierda("", 7) << "| " << izquierda("Mas corta (km)", 30) << "| Mas rapida (tiempo)" << endl;
    cout << "  -------+-------------------------------+-------------------------------" << endl;
    for (int medio = TREN; medio <= CARRO; medio++) {
        cout << "  " << izquierda(medio == TREN ? "Tren" : "Carro", 7) << "| "
             << izquierda(celda(r[medio][POR_KM]), 30) << "| " << celda(r[medio][POR_MINUTOS]) << endl;
    }

    cout << endl << "Observaciones" << endl;
    bool alguna = false;
    for (int medio = TREN; medio <= CARRO; medio++) {
        const ResultadoDijkstra &corta = r[medio][POR_KM];
        const ResultadoDijkstra &rapida = r[medio][POR_MINUTOS];
        if (!corta.hayRuta) {
            cout << "  - No hay ruta en " << nombreMedio(medio) << " de " << nomO << " a " << nomD << "." << endl;
            continue;
        }
        alguna = true;
        if (corta.camino == rapida.camino) {
            cout << "  - En " << nombreMedio(medio) << " la ruta mas corta y la mas rapida son la MISMA." << endl;
        } else {
            cout << "  - En " << nombreMedio(medio) << " la ruta mas corta y la mas rapida son DIFERENTES:" << endl;
            cout << "      la mas rapida recorre " << (rapida.km - corta.km) << " km mas y ahorra "
                 << formatoTiempo(corta.minutos - rapida.minutos) << " h." << endl;
        }
    }
    if (!alguna) {
        cout << "  - No existe ninguna ruta (ni en tren ni en carro) de " << nomO << " a " << nomD << "." << endl;
    }
    const ResultadoDijkstra &tren = r[TREN][POR_MINUTOS];
    const ResultadoDijkstra &carro = r[CARRO][POR_MINUTOS];
    if (tren.hayRuta && carro.hayRuta) {
        if (tren.minutos < carro.minutos) {
            cout << "  - El tren es mas rapido: " << formatoTiempo(tren.minutos) << " h contra "
                 << formatoTiempo(carro.minutos) << " h en carro." << endl;
        } else if (carro.minutos < tren.minutos) {
            cout << "  - El carro es mas rapido: " << formatoTiempo(carro.minutos) << " h contra "
                 << formatoTiempo(tren.minutos) << " h en tren." << endl;
        } else {
            cout << "  - Tren y carro tardan lo mismo: " << formatoTiempo(tren.minutos) << " h." << endl;
        }
    } else if (tren.hayRuta || carro.hayRuta) {
        cout << "  - Solo se puede ir en " << (tren.hayRuta ? "tren" : "carro") << "." << endl;
    }
    cout << "  Tu prediccion: misma ruta? " << pMisma << " | medio mas rapido: " << pMedio << endl;
    return true;
}

// ----------------------------------------------------------------------
// main
// ----------------------------------------------------------------------

bool existeArchivo(const string &ruta) {
    ifstream f(ruta.c_str());
    return (bool)f;
}

int main(int argc, char *argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // Archivo: el que se pase como argumento o el de data/
    vector<string> candidatos;
    if (argc > 1) candidatos.push_back(argv[1]);
    candidatos.push_back("data/EuropeCities2026.csv");
    candidatos.push_back("EuropeCities2026.csv");
    candidatos.push_back("../data/EuropeCities2026.csv");
    for (int i = 0; i < (int)candidatos.size() && archivoDatos == ""; i++) {
        if (existeArchivo(candidatos[i])) archivoDatos = candidatos[i];
    }
    while (archivoDatos == "") {
        string ruta;
        if (!leeLinea("No encontre EuropeCities2026.csv. Escribe la ruta del archivo: ", ruta)) {
            return 0;
        }
        ruta = recorta(ruta);
        if (existeArchivo(ruta)) {
            archivoDatos = ruta;
        } else {
            cout << "  No se pudo abrir \"" << ruta << "\"." << endl;
        }
    }
    if (!cargar()) {
        cout << "ERROR: no se pudo leer " << archivoDatos << endl;
        return 1;
    }

    while (true) {
        titulo("MENU");
        cout << "  1. Ciudades en orden alfabetico" << endl;
        cout << "  2. Lista de adyacencias" << endl;
        cout << "  3. Recorridos del grafo (BFS y DFS)" << endl;
        cout << "  4. Rutas entre dos ciudades (Dijkstra)" << endl;
        cout << "  5. Salir" << endl;
        int opcion = leeOpcion("Opcion: ", 1, 5);
        bool sigue = true;
        if (opcion == 1) sigue = opcionAlfabetico();
        else if (opcion == 2) opcionAdyacencias();
        else if (opcion == 3) sigue = opcionRecorridos();
        else if (opcion == 4) sigue = opcionRutas();
        if (opcion == 5 || opcion == -1 || !sigue) {
            break;
        }
    }
    cout << endl << "Hasta luego." << endl;
    return 0;
}
