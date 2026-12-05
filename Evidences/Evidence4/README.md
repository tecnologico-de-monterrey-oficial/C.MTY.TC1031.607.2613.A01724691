# Evidencia 4 — Rutas entre ciudades de Europa (tabla hash + grafo + Dijkstra)

Programa en C++ que lee `EuropeCities2026.csv`, valida cada renglón, guarda las
ciudades en una **tabla hash con encadenamiento** y las conexiones en un **grafo
dirigido con lista de adyacencias**, y encuentra la ruta más corta (km) y la más
rápida (tiempo) en tren y en carro con **Dijkstra** y un **min-heap propio**.

## Carpetas

- `data/` → `EuropeCities2026.csv`
- `include/` → estructuras y utilidades (ver tabla)
- `src/` → `main.cpp` (aplicación) y `tests.cpp` (pruebas + experimento B.3)
- `out/` → `output602-1.out` … `output602-4.out`, `tests.txt` (salida de las pruebas)
  y `corrida_completa.txt` (salida de los casos obligatorios)
- `docs/` → documento de la evidencia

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

## Pruebas obligatorias (opción 4)

La salida completa está en `out/corrida_completa.txt`.

### Lisboa → Helsinki

```
         | Mas corta (km)                | Mas rapida (tiempo)
  -------+-------------------------------+-------------------------------
  Tren   | 4691 km, 63:50 h, 15 tramos   | 5642 km, 46:51 h, 14 tramos
  Carro  | 5207 km, 55:57 h, 11 tramos   | 5207 km, 55:57 h, 11 tramos
```

- Tren, más corta: Lisboa → Faro → Sevilla → Barcelona → Montpellier → Marseille → Nice → Milan → Venice → Vienna → Warsaw → Bialystok → Vilnius → Riga → Tallinn → Helsinki
- Tren, más rápida: Lisboa → Faro → Sevilla → Madrid → Barcelona → Montpellier → Marseille → Lyon → Paris → Frankfurt → Hamburg → Copenhagen → Stockholm → Tallinn → Helsinki
- Carro (ambas): Lisboa → Faro → Sevilla → Madrid → Bordeaux → Paris → Frankfurt → Hamburg → Copenhagen → Stockholm → Tallinn → Helsinki

En tren la más rápida recorre 951 km más y ahorra 16:59 h. El tren es más rápido
que el carro (46:51 h contra 55:57 h).

### Barcelona → Sevilla y Sevilla → Barcelona

```
Barcelona -> Sevilla
  Tren   | 550 km, 5:40 h, 1 tramo       | 1099 km, 5:20 h, 2 tramos   (via Madrid)
  Carro  | 994 km, 9:49 h, 1 tramo       | 994 km, 9:49 h, 1 tramo

Sevilla -> Barcelona
  Tren   | 550 km, 5:40 h, 1 tramo       | 1099 km, 5:05 h, 2 tramos   (via Madrid)
  Carro  | 993 km, 10:16 h, 1 tramo      | 1056 km, 9:20 h, 2 tramos   (via Madrid)
```

El grafo es dirigido: Madrid → Barcelona en tren tarda 2:30 y Barcelona → Madrid
2:45, y en carro Sevilla → Barcelona directo tarda 10:16 contra 9:49 en el otro
sentido. Por eso en carro la ruta más rápida cambia según el sentido.

### Madrid → Dubrovnik

```
  No hay ruta en tren de Madrid a Dubrovnik
  Carro: Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice
         -> Ljubljana -> Zagreb -> Split -> Dubrovnik   2719 km, 32:22 h, 10 tramos
```

Split ↔ Dubrovnik solo existe en carro.

### Madrid → Reykjavik

```
  No hay ruta en tren de Madrid a Reykjavik
  No hay ruta en carro de Madrid a Reykjavik
  - No existe ninguna ruta (ni en tren ni en carro) de Madrid a Reykjavik.
```

### Ciudad que solo aparece en un renglón inválido (Vigo, línea 118)

```
Ciudad de origen :   La ciudad "Vigo" no existe en el grafo (clave buscada: "vigo", 1 comparacion en la tabla hash). Intenta de nuevo.
```

### Pareja elegida: Madrid → Paris

```
  Tren   | 1189 km, 9:49 h, 2 tramos     | 1739 km, 9:23 h, 5 tramos
  Carro  | 1250 km, 13:00 h, 2 tramos    | 1250 km, 13:00 h, 2 tramos
```

En tren la más corta es Madrid → Bordeaux → Paris, pero la más rápida da la vuelta
por Barcelona → Montpellier → Marseille → Lyon → Paris: 550 km más y 26 min menos.

**¿Por qué no siempre coinciden?** Dijkstra minimiza la suma de los pesos que le
das. Los km y los minutos de un tramo no son proporcionales: una línea de alta
velocidad (Madrid–Barcelona, Paris–Lyon) recorre muchos km en poco tiempo, mientras
que un tramo corto puede ser lento (Madrid–Bordeaux en tren: 7:45 para 673 km).
Por eso el camino con menos km puede no ser el de menos minutos.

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

> Pendiente: escribir mis predicciones (posición de Málaga y Östersund, ruta más
> corta vs. más rápida, tren vs. carro, lista más larga en B.3) y la reflexión.
