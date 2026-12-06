# Evidencia 4 — Rutas entre ciudades de Europa (tabla hash + grafo + Dijkstra)

Programa en C++ que lee `EuropeCities2026.csv`, valida cada renglón, guarda las
ciudades en una **tabla hash con encadenamiento** y las conexiones en un **grafo
dirigido con lista de adyacencias**, y encuentra la ruta más corta (km) y la más
rápida (tiempo) en tren y en carro con **Dijkstra** y un **min-heap propio**.

## Video y documento

[Carpeta de Google Drive](https://drive.google.com/drive/u/1/folders/1VhtPHCA2KJydhp0PpWLPZk0TaN9v8WG_)

## Carpetas

- `data/` → `EuropeCities2026.csv`
- `include/` → estructuras y utilidades (ver tabla)
- `src/` → `main.cpp` (aplicación) y `tests.cpp` (pruebas + experimento B.3)
- `out/` → `output602-1.out` … `output602-4.out`, `tests.txt` (salida de las pruebas)
  y `corrida_completa.txt` (salida de los casos obligatorios)
- `docs/` → documento de la evidencia (también en la carpeta de Drive)

## Parte A — Estructuras

| Archivo | Contenido |
|---|---|
| `TablaHash.h` | Encadenamiento (`vector<list<ParHash>>`). Hash polinomial base 31 con Horner y `mod m` en cada paso. `m = 11`; después de cada inserción, si α = n/m > 0.75, *rehash* al primer primo ≥ 2m. `insert`, `search` (regresa el valor y las comparaciones), estadísticas (m, n, α, vacías, lista más larga, rehashes) y promedio de comparaciones de búsqueda exitosa. También tiene `h(k) = primer carácter mod m` para el experimento B.3 |
| `Grafo.h` | Lista de adyacencias. Cada `Arista` guarda el destino y un `Medio` para tren y otro para carro (minutos, km y `existe`, que es la marca de “no hay conexión”). BFS con `queue`, DFS recursivo en preorden y Dijkstra |
| `Heap.h` | El `Heap<T, Comp>` de la Evidencia 3. Con `Menor<Estado>` es el min-heap de Dijkstra |
| `MergeSort.h` | Merge Sort estable con contador de comparaciones |
| `Ruta.h` | `Ruta` (un renglón válido) y la validación de cada campo |
| `Mapa.h` | Carga del archivo: valida, descarta con línea y motivo, llena tabla hash + grafo y ordena los vecinos alfabéticamente |
| `Texto.h` | Normalización (minúsculas y sin acentos, UTF-8), ancho visible para alinear y formato `h:mm` |

No se usa `map`, `set`, `unordered_*`, `multiset`, `priority_queue`,
`make_heap`/`push_heap`/`pop_heap` ni `std::sort`/`std::stable_sort`.

**Dijkstra con eliminación perezosa:** no hay *decrease-key*. Cuando `dist[v]`
mejora se mete otro `(costo, v)` al heap; al sacar un estado con
`costo > dist[v]` se descarta. Contadores: `push`, `pop`, `pop descartados`
(estados viejos) y `relajaciones` (veces que se mejoró `dist[v]`). Medio (tren/carro)
y métrica (km/minutos) son parámetros; las aristas sin ese medio se ignoran.

### Pruebas (`src/tests.cpp`)

Grafo hecho a mano (A…F) con resultados calculados en papel:

```
arista   tren (min, km)   carro (min, km)
A -> B     60, 100           90,  90
A -> C     30, 200          120, 150
A -> D     30, 500             -
B -> A       -               90,  90
B -> D     60, 100           60,  80
C -> D     30, 150             -
D -> E       -               30,  40
F -> A     10,  10           10,  10
```

- BFS desde A = A B C D E (niveles 0 1 1 1 2), DFS = A B D E C, F no alcanzable.
- Tren A→D por km = A-B-D (200 km, 2:00); por minutos = A-D (0:30, 500 km): **diferentes**.
  Contadores por km: push 5, pop 5, descartados 1 (el `D(500)` viejo), relajaciones 4.
- Tren A→E no hay ruta; carro A→E = A-B-D-E (210 km, 3:00).
- Tabla hash: `h("abc") = 5` con m = 11; el primer rehash ocurre en la 9.ª inserción
  (11 → 23) y el segundo en la 18.ª (23 → 47).
- Validación de cada tipo de renglón inválido, normalización (`MÁLAGA`, `Kraków`,
  `Wrocław`, Latin-1), Merge Sort y min-heap.

Resultado: **58 pruebas, 0 fallas** (`out/tests.txt`).

## Compilar y ejecutar

Desde la carpeta `Evidence4`:

```bash
# Pruebas y experimento B.3
g++ -std=c++11 -Wall -static -Iinclude src/tests.cpp -o tests.exe
./tests.exe

# Aplicación
g++ -std=c++11 -Wall -O2 -static -Iinclude src/main.cpp -o evidencia4.exe
./evidencia4.exe
```

El programa busca `data/EuropeCities2026.csv` (o la ruta que se pase como
argumento); si no lo encuentra, la pide. En Windows pone la consola en UTF-8 para
que se vean los acentos.

## B.1 Carga

```
Renglones descartados:
  Linea 44: origen y destino son la misma ciudad (Bern)
  Linea 55: tiempo de tren invalido: "1:75" (se espera h:mm con minutos 00-59)
  Linea 68: tiene 4 campos (se esperan 6)
  Linea 103: ciudad de destino vacia
  Linea 118: distancia de tren invalida: "-170" (se espera un entero positivo)
  Linea 191: conexion repetida Riga -> Tallinn (se conserva la primera)
  Linea 236: no tiene datos de tren ni de carro

Renglones leidos      : 237 (sin contar el encabezado)
Renglones validos     : 230
Renglones descartados : 7
Ciudades (vertices)   : 85
Conexiones (aristas)  : 230
Tabla hash (polinomial base 31, encadenamiento)
  m (casillas)          : 197
  n (ciudades)          : 85
  alfa = n/m            : 0.431
  casillas vacias       : 127
  lista mas larga       : 3
  rehashes              : 4
```

**Geneva** (línea 55) y **Vigo** (línea 118) solo aparecen en renglones inválidos,
así que no existen en el grafo.

## B.2 Menú

1. **Ciudades en orden alfabético** — Merge Sort por nombre normalizado (empate:
   nombre original). 85 ciudades, 432 comparaciones → `out/output602-1.out`.
   Málaga queda en la posición **46** y Östersund en la **54**. Comparando los
   `string` originales quedarían en la 50 (después de Munich) y la 85 (al final),
   porque la letra acentuada empieza con el byte UTF-8 `0xC3`, mayor que cualquier
   letra ASCII.
2. **Lista de adyacencias** → `out/output602-2.out`, ciudades y vecinos en orden alfabético.
3. **Recorridos** — BFS con nivel y DFS en preorden → `out/output602-3.out` y
   `out/output602-4.out`. Desde Madrid se alcanzan 82 de 85 ciudades;
   `No alcanzables: Akureyri, Höfn, Reykjavik` (Islandia no tiene conexiones con el continente).
4. **Rutas entre dos ciudades** — cuatro Dijkstra (tren/carro × km/minutos).
5. Salir.

Las ciudades se leen con `getline` y se aceptan en mayúsculas, minúsculas y sin
acentos (`malaga`, `MALAGA`, `Málaga`, `Reykjavík`). Una opción inválida, un
renglón vacío o una ciudad inexistente solo muestran un aviso y se vuelve a preguntar.

## B.3 Experimento: función hash

Misma tabla y mismo rehash, dos funciones (salida de `tests.exe`):

```
                                    Polinomial    Primer caracter
  m final                           197           197
  alfa                              0.431         0.431
  casillas vacias                   127           176
  lista mas larga                   3             15
  rehashes                          4             4
  comparaciones prom. (exitosa)     1.200         3.647
```

Con *primer carácter* solo hay 21 letras iniciales distintas, así que a lo más se
usan 21 casillas sin importar m; la lista más larga son las 15 ciudades que
empiezan con “b”.

## Predicciones y reflexión

### Predicciones contra resultados

| Predicción (antes de correr) | Resultado | ¿Acerté? |
|---|---|---|
| Si comparo los `string` tal cual, Málaga y Östersund quedan mal ordenadas; normalizando, Málaga va entre Madrid y Marseille y Östersund entre Oslo y Pamplona | Normalizado: Málaga en la 46 y Östersund en la 54. Sin normalizar: 50 y 85 (al final, por el byte `0xC3`) | Sí. No esperaba que Málaga quedara *después* de Munich; pensé que solo Östersund se iría al final |
| La ruta más corta en km y la más rápida no siempre coinciden, sobre todo en tren | Lisboa → Helsinki en tren: 4691 km vs. 5642 km, y la más rápida ahorra casi 17 h. Madrid → Paris en tren también cambia | Sí |
| En carro coincidirán más seguido que en tren | En carro coinciden en Lisboa → Helsinki, Barcelona → Sevilla y Madrid → Paris; solo cambia en Sevilla → Barcelona | Sí |
| En distancias largas el carro será más rápido que el tren | Lisboa → Helsinki: tren 46:51 h contra carro 55:57 h | No: la alta velocidad (España, Francia) compensa las vueltas del tren |
| Barcelona → Sevilla y Sevilla → Barcelona darán lo mismo | En carro la más rápida cambia (directo vs. vía Madrid) | No: olvidé que el grafo es dirigido y los tiempos de ida y vuelta son distintos |
| Con *primer carácter* la lista más larga tendría unas 8–10 ciudades | 15 (las que empiezan con “b”) y 176 casillas vacías de 197 | Parcialmente: sabía que sería mucho peor, pero me quedé corto |

### Reflexión

La tabla hash resolvió bien el problema de traducir un nombre de ciudad a su
vértice: con la función polinomial, α = 0.431 y en promedio 1.2 comparaciones por
búsqueda exitosa, prácticamente O(1). El experimento B.3 mostró que el factor de
carga no basta para que la tabla sea buena: con *primer carácter* α es el mismo,
pero solo se usan 21 casillas y una búsqueda cuesta en promedio 3.6 comparaciones.
La calidad de la función hash importa tanto como el tamaño de la tabla.

La lista de adyacencias fue la representación correcta porque el grafo es disperso
(85 vértices y 230 aristas; una matriz tendría 7225 celdas casi todas vacías) y
porque cada arista necesita guardar dos medios con dos pesos cada uno. Guardar tren
y carro en la misma arista con la marca `existe` permitió correr Dijkstra con el
medio y la métrica como parámetros, sin construir cuatro grafos.

Dijkstra con min-heap y eliminación perezosa cuesta O((V + E) log E). Sin
*decrease-key* el heap puede tener estados repetidos, pero los contadores muestran
que los descartados son pocos, así que la implementación es más simple sin perder
eficiencia. BFS y DFS sirvieron para algo práctico: detectar que Islandia
(Akureyri, Höfn, Reykjavik) está desconectada antes de buscar rutas.

Lo que más aprendí es que el modelo cambia las respuestas: el grafo dirigido hace
que ida y vuelta no sean iguales, y como km y minutos no son proporcionales, “la
mejor ruta” depende de qué se minimice. También que la validación de la entrada es
parte del algoritmo: un renglón con `1:75` o una distancia negativa, si no se
descartan, hacen que Dijkstra dé respuestas incorrectas sin ningún error visible.
Como mejora, usaría A* con la distancia geográfica como heurística para explorar
menos vértices en rutas largas.
