# Act 3.2 - Tablas Hash (encadenamiento vs sondeo lineal)

## Como correrlo

```
g++ -std=c++17 main.cpp -o hash
./hash
```

`Students.csv` tiene que estar en la misma carpeta. El programa corre los 6 pasos del escenario y escribe:

- `encadenamiento.out` → lo de la tabla con encadenamiento
- `sondeo.out` → lo de la tabla con sondeo lineal (incluye el modo sin lapidas)
- `funciones_hash.out` → la tabla de comparacion de funciones hash

## Archivos

- `Hash.h` → las 3 funciones hash (mod m, polinomial base 31, la mia)
- `TablaEncadenamiento.h` → `vector<list<string>>`
- `TablaSondeoLineal.h` → `vector<Casilla>` con estado VACIA / OCUPADA / BORRADA y modo sin lapidas
- `main.cpp` → lee el csv y corre el escenario

## Como cuento las cosas

- **Comparaciones (encadenamiento):** cada matricula de la lista que comparo con la que busco. Lista vacia = 0.
- **Sondeos (sondeo lineal):** cada casilla que reviso, incluida la VACIA donde termina una busqueda sin exito.
- **Colisiones (encadenamiento):** matriculas que cayeron en una casilla que ya tenia a alguien (en cada lista, todas menos la primera).
- **Colisiones (sondeo):** matriculas que no quedaron en su casilla `h`.
- **Promedio de busqueda exitosa:** busco cada matricula que esta en la tabla y saco el promedio de comparaciones / sondeos.

## Predicciones

**Paso 1 - ¿Cual tendra peor promedio de busqueda?**
El sondeo lineal. Con 28 matriculas en 31 casillas el factor de carga es α ≈ 0.90, casi llena. En sondeo lineal las colisiones ocupan la casilla de al lado, eso forma bloques grandes y cualquier matricula que caiga en un bloque tiene que recorrerlo. En encadenamiento una colision solo hace mas larga su propia lista.

**Paso 3 - ¿Cuantas fallan sin lapidas?**
Creo que van a fallar 4 de las 6 búsquedas, porque al eliminar las matrículas se crean espacios vacíos en medio de los bloques. Esto hace que la búsqueda se detenga antes de encontrar algunas matrículas que siguen inscritas. Además, la matrícula que se dio de baja tampoco se encontrará.

## Resultados

| Paso | Encadenamiento | Sondeo lineal |
|---|---|---|
| 1. Carga (m = 31) | vacias 14, colisiones 11, lista mas larga 4, promedio **1.536** | vacias 3, colisiones 13, bloque mas largo 26, promedio **2.821** |
| 3. Busquedas | 5 encontradas, A01287161 no (0 comparaciones, su lista quedo vacia) | Con lapidas: 1 falla (A01287161, **21 sondeos**). Sin lapidas: **fallan las 6** |
| 4. Altas | A00846007 rechazada; A01700026, A01287161 y A01700009 insertadas | A00846007 rechazada (2 sondeos); A01700026 en casilla 17 (14 sondeos, reusa lapida); A01287161 en casilla 10 (21 sondeos, reusa lapida); A01700009 en casilla 0 (1 sondeo) |
| 5. Estadisticas | promedio 1.536 → **1.500** | promedio 2.821 → **2.821**, queda 1 casilla BORRADA |
| 6. Rehash m = 67 | vacias 42, lista mas larga 2, promedio **1.107** | vacias 39, bloque mas largo 4, promedio **1.179** |

**Paso 5 - ¿Cambio el promedio?** Hay los mismos 28 alumnos pero no son los mismos: salieron 3 y entraron 3 distintos. En encadenamiento bajo un poco (1.536 → 1.500) porque las nuevas cayeron en listas cortas o vacias. En sondeo quedo exactamente igual (2.821): las 3 que salieron estaban en su propia casilla `h` (1 sondeo cada una) y las 3 que entraron tambien quedaron en su casilla `h` (A01700026 en la 17, A01287161 en la 10 y A01700009 en la 0). Para las demas no cambia nada porque una lapida cuesta lo mismo que una casilla ocupada al pasar por ella.

## Preguntas

**1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?**

Porque al eliminar una matrícula sin usar lápidas, la casilla queda vacía y la búsqueda se detiene ahí, aunque la matrícula que estamos buscando esté más adelante. En encadenamiento esto no pasa porque simplemente se elimina el elemento de la lista sin afectar la búsqueda de los demás.

**2. En el paso 3, buscar A01287161 cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?**

Esto pasa porque, aunque la matrícula ya fue eliminada, la búsqueda sigue recorriendo las casillas hasta encontrar una vacía. Si hubiera cientos de bajas, se acumularían muchas lápidas y las búsquedas serían cada vez más lentas. Para solucionar esto se podría hacer un rehash.

**3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?**

Se habría insertado la misma matrícula dos veces, ya que esta todavía existe en otra casilla más adelante. Por eso es importante seguir buscando antes de insertar en una lápida y así evitar duplicados.

**4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?**

El sondeo lineal se degrada más porque casi todas las casillas están ocupadas y se necesita recorrer más posiciones para buscar o insertar una matrícula. Con m = 67 hay más espacio disponible y el factor de carga baja aproximadamente a 0.42, lo que ayuda a reducir las colisiones y mejorar las búsquedas.

**5. ¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.**

Una buena función hash distribuye las matrículas de manera uniforme para evitar que se acumulen en las mismas casillas. Por ejemplo, la función polinomial de base 31 con m = 31 no es una buena opción porque al final solo toma en cuenta el último dígito de la matrícula. Esto provoca más colisiones. Una mejor función tendría listas y bloques más cortos, haciendo las búsquedas más rápidas.

## Mi funcion hash

Parto el numero de la matricula en dos pedazos y los combino con pesos primos distintos:

```
prefijo = numero / 1000      (A01287044 -> 1287)
final   = numero % 1000      (A01287044 -> 44)
h(k)    = (prefijo * 13 + final * 7) mod m
```

Idea: muchas matriculas del grupo comparten el prefijo (A0128..., A0084..., A0177...). El prefijo manda a todo ese grupo a una zona de la tabla y el final (los ultimos 3 digitos, que es lo que mas cambia entre alumnos) las reparte dentro de esa zona. Con `numero mod m` las de un mismo grupo terminan juntas y se forma un bloque enorme en sondeo lineal.

## Comparacion de funciones (sin bajas)

"Vacias" son las casillas vacias en la tabla de encadenamiento (en sondeo siempre son m - n).

| Funcion | m | Vacias | Lista mas larga | Bloque mas largo |
|---|---|---|---|---|
| h(k) = numero mod m | 31 | 14 | 4 | 26 |
| h(k) = numero mod m | 67 | 42 | 2 | 4 |
| Polinomial base 31 (con la A) | 31 | 21 | 7 | 28 |
| Polinomial base 31 (con la A) | 67 | 42 | 2 | 6 |
| La mia | 31 | 11 | 2 | 17 |
| La mia | 67 | 42 | 2 | 4 |

Con m = 31 la mia reparte mejor: menos casillas vacias (11 contra 14), la lista mas larga baja de 4 a 2 y el bloque mas largo de 26 a 17. Con m = 67 queda igual que `numero mod m`, porque con α ≈ 0.42 hay tanto espacio que cualquier funcion razonable sale bien. La polinomial con m = 31 es la peor: como 31 mod 31 = 0, solo cuenta el ultimo caracter, y por eso tiene 21 casillas vacias y una lista de 7.

## Uso de IA

Utilicé ChatGPT como apoyo para entender mejor el funcionamiento de las tablas hash y las lápidas