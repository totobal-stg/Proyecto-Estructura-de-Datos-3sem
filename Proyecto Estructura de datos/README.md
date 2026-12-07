# 8-Puzzle con A*

Proyecto Final de **Estructuras de Datos II** — Ing. en Sistemas Computacionales, UAA.
Profesor: Eduardo Serna-Pérez

**Integrantes:** Cristobal Adrian Esparza Zavala & Noe Salvador Cuellar Jimenez
**Grupo:** 3°C

## Descripción
Juego 8-puzzle en C++ con gráficos en [raylib](https://www.raylib.com). Tiene dos modos:

- **Manual:** el jugador mueve las fichas con el mouse. Nivel 1 con sugerencias (A*) y nivel 2 sin ayuda y con más puntos.
- **Inteligente:** el jugador elige el inicio y la meta, y el programa muestra la solución calculada con A* paso a paso.

Las puntuaciones se guardan por alias en `puntuaciones.txt` y hay un reporte ordenado de mayor a menor.

## Requisitos
- Windows
- Visual Studio Code con la extensión **C/C++** (Microsoft)
- Plantilla *Raylib-CPP-Starter-Template-for-VSCODE-V2* (incluye raylib y el compilador MinGW)

## Cómo ejecutarlo
1. Abre la carpeta de la plantilla en VS Code.
2. Coloca el código en `src/` [AJUSTAR: lista los archivos, por ejemplo `main.cpp`].
3. Abre **Run and Debug** (`Ctrl+Shift+D`), elige **Debug** y pulsa el triángulo verde.
   También sirve compilar con `mingw32-make` desde la carpeta que contiene el `Makefile`.

## Uso
| Pantalla | Qué hacer |
|---|---|
| Menú | Elegir modo, ver el reporte o salir |
| Manual | Clic en una ficha junto al espacio vacío. *Nuevo juego* y, en nivel 1, *Sugerir* |
| Inteligente | Clic en una casilla y teclear 0-8 (0 = vacío) para editar inicio y meta. *Resolver (A\*)* y luego *Anterior* / *Siguiente* |
| Reporte | Lista de jugadores de mayor a menor puntuación |

## Puntuación
Puntos = máximo entre 100 y (base − 10 × movimientos). Base 1000 en el nivel 1 y 2000 en el nivel 2. Se acumulan por alias.

## Estructura del código
| Elemento | Función |
|---|---|
| `Tablero` | Estado 3x3, movimientos, sucesores, comprobación de solución |
| `resolverAEstrella` | A* con distancia Manhattan (cola de prioridad + tabla hash) |
| `Puntuaciones` | Lectura y escritura del archivo de puntuaciones |
| `Modo` → `ModoManual`, `ModoInteligente` | Clase abstracta y sus hijas (herencia y polimorfismo) |

## Documentación
https://github.com/totobal-stg/Proyecto-Estructura-de-Datos-3sem/tree/main/Proyecto%20Estructura%20de%20datos
