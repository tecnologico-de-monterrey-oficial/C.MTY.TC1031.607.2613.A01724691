# Evidencia 2 — Analizador de logs con estructuras lineales

Programa en C++ que lee un log de seguridad con una **Fila**, guarda los registros
en una **lista doblemente ligada**, los ordena con **Merge Sort**, busca por día y
usa una **Pila** para mostrarlos en orden descendente.

## Video y documento

[Carpeta de Google Drive](https://drive.google.com/drive/u/1/folders/14Cspz5o75fKL3KHUzPrVOm57BYJ-0MFh)

## Carpetas

- `data/` → logs de entrada (`log607-1.txt`, `log607-2.txt`, `log_invalidos.txt`)
- `src/` → `main.cpp` (aplicación) y `pruebas.cpp` (pruebas de las estructuras)
- `include/` → `Node.h`, `LinkedList.h`, `Stack.h`, `Queue.h`, `DoublyLinkedList.h`, `Registro.h`
- `docs/` → documento de evidencia
- `out/` → `output608.out` (registros ordenados) y `pruebas.txt`

## Compilar y ejecutar

Desde la carpeta `Evidence2`:

```bash
# Pruebas de las estructuras
g++ -std=c++11 -Iinclude src/pruebas.cpp -o pruebas.exe
./pruebas.exe

# Aplicación
g++ -std=c++11 -Iinclude src/main.cpp -o evidencia2.exe
./evidencia2.exe
```

## Formato de fechas

Cada línea del log:

```
Sep 29 2024 14:37:38 10.14.19.188 Unauthorized Access Attempts
```

- Mes: `Jan`, `Feb`, ..., `Dec`
- Día: `01` a `31` (debe existir en ese mes)
- Año: 4 dígitos
- Hora: `HH:MM:SS` (24 horas)

Para buscar por día se escribe solo la fecha: `Sep 14 2024`

## Menú

1. Ordenar por fecha y hora (Merge Sort)
2. Buscar logs por día
3. Mostrar logs del día en orden descendente (Pila)
4. Estadísticas del archivo
0. Salir
