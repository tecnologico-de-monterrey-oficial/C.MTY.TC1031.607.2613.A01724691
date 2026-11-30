# Evidencia 3 — Analizador de logs con Heap y BST

Programa en C++ que lee un log de seguridad en formato JSON, ordena los registros
con **Heap Sort** (MaxHeap y MinHeap propios), cuenta las apariciones de cada IP
con un **BST** y saca el top 10 de IPs con un **MaxHeap**.

## Video y documento

[Carpeta de Google Drive](https://drive.google.com/drive/u/1/folders/1TmGShoPDXj-JEK86DM9rLg5ejm41mkaY)

## Carpetas

- `data/` → logs de entrada (`log608-3.json`, `log_invalidos.json`)
- `src/` → `main.cpp` (aplicación) y `pruebas.cpp` (pruebas de las estructuras)
- `include/` → `Heap.h`, `HeapSort.h`, `NodeBST.h`, `BST.h`, `IP.h`, `LectorJSON.h`, `Registro.h`
- `docs/` → documento de evidencia
- `out/` → `output608-1.out`, `output608-2.out` (registros ordenados) y `pruebas.txt`

## Parte A — Estructuras

| Archivo | Contenido |
|---|---|
| `Heap.h` | `Heap<T, Comp>` sobre un `vector`. `Mayor<T>` lo hace MaxHeap y `Menor<T>` MinHeap. `push`, `pop`, `top`, `size`, `empty`, `height`, `subir`/`bajar` con contador de comparaciones |
| `HeapSort.h` | `heapSort(datos, heap, altura)`: inserta todo y extrae uno por uno |
| `BST.h` | BST con contador por nodo: una llave repetida incrementa el contador. `insert`, `search` (regresa el contador y las comparaciones), `size`, `height`, `inorden` |
| `IP.h` | `IP` (texto + valor numérico) y su validación |
| `LectorJSON.h` | Lector propio del arreglo de objetos JSON |
| `Registro.h` | `Registro`, validación de cada campo y formato de salida |

No se usa `priority_queue`, `make_heap`, `sort`, `set`, `map` ni similares.

## Compilar y ejecutar

Desde la carpeta `Evidence3`:

```bash
# Pruebas de las estructuras
g++ -std=c++11 -Iinclude src/pruebas.cpp -o pruebas.exe
./pruebas.exe

# Aplicación
g++ -std=c++11 -O2 -Iinclude src/main.cpp -o evidencia3.exe
./evidencia3.exe
```

> En Windows, si el programa se cierra solo al leer el archivo, se está cargando
> otro `libstdc++-6.dll` (por ejemplo el de Git). Compila con `-static` o pon la
> carpeta `bin` de tu compilador primero en el PATH.

## Formato

Cada objeto del JSON:

```json
{"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.14.131", "message": "SQL Injection Attempt"}
```

Se valida que estén todos los campos, que el mes exista (`Jan` ... `Dec`), que el día
exista en ese mes y año (bisiestos), que la hora sea `HH:MM:SS` en rango, que la IP
tenga 4 octetos de 0 a 255 y que el mensaje no esté vacío. Los inválidos se listan con
su número de registro, la línea del archivo y el motivo.

Cada línea de los archivos de salida:

```
Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt
```

## Menú

1. Ordenar de mayor a menor (MaxHeap) → `out/output608-1.out`
2. Ordenar de menor a mayor (MinHeap) → `out/output608-2.out`
3. Top 10 de IPs con más registros (BST + MaxHeap, empates por IP menor)
4. Buscar una IP (BST): apariciones, comparaciones, altura y ⌈log₂ n⌉
5. Salir

En las opciones 1 y 2 se pide una predicción de cómo crecen las comparaciones al
duplicar los registros. Para revisarla, el programa también ordena la primera mitad
de los registros y compara: pasar de n/2 a n es duplicar el archivo.
