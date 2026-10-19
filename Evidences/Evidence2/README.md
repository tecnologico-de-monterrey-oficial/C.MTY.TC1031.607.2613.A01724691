# Evidencia 2 — Estructuras de datos lineales en logs de seguridad

## Estructura de carpetas

| Carpeta | Para qué sirve |
|---|---|
| `data/` | Archivos de entrada: `log608-1.txt` y `log608-2.txt`. Solo se leen. |
| `src/` | Código fuente principal del proyecto (archivos `.cpp`). |
| `include/` | Archivos de cabecera: `Node.h`, `LinkedList.h`, `Stack.h`, `Queue.h`, `DoublyLinkedList.h`. |
| `docs/` | Documento de evidencia (`Evidencia2.pdf` o Word). |
| `out/` | Archivo generado por la app: `output608.out`. |

## Cómo compilar y ejecutar

Desde la carpeta `Evidence2`:

**Parte A — programa de pruebas de las estructuras**

```bash
g++ -std=c++11 -Wall -Iinclude src/pruebas.cpp -o pruebas.exe
./pruebas.exe > out/pruebas.txt
```

La salida queda en `out/pruebas.txt` para pegarla en el documento de evidencia.

**Parte B — aplicación de logs**

```bash
g++ -std=c++11 -O2 -Iinclude src/main.cpp -o evidencia2.exe
./evidencia2.exe
```

El programa debe ejecutarse **desde la carpeta `Evidence2`**, porque busca los
archivos en `data/` y escribe en `out/` con rutas relativas.

## Formato de fechas esperado

Cada línea del log tiene esta forma:

```
Sep 29 2024 14:37:38 10.14.19.188 Unauthorized Access Attempts
```

- **Mes**: tres letras en inglés (`Jan`, `Feb`, ..., `Dec`)
- **Día**: dos dígitos (`01` a `31`)
- **Año**: cuatro dígitos
- **Hora**: `HH:MM:SS` en formato de 24 horas
- **IP**: dirección IPv4
- **Razón**: texto libre, puede tener varias palabras
