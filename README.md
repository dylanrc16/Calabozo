# Un calabozo - Versión apoyo mutuo

Proyecto 3 de Estructuras de Datos, Tecnológico de Costa Rica.

Juego de texto por turnos: una banda solarpunk recorre un mundo de lugares
de Costa Rica unidos por portales, deteniendo proyectos dañinos, expulsando
actores que atacan y cumpliendo misiones, mientras cuida su salud física y mental.

## Integrantes
- Dylan Rodríguez
- (compañero)

## Compilar

Linux:
```
gcc -Wall -Wextra -g -Iinclude -o calabozo src/*.c
```

Windows (PowerShell, MinGW/MSYS2):
```
gcc -Wall -Wextra -g -Iinclude -o calabozo src/main.c src/grafo.c src/lugar.c src/pila.c src/algoritmos.c src/unionfind.c src/monticulo.c src/lista.c src/catalogo.c src/banda.c src/partida.c src/guardado.c src/juego.c src/consola.c src/mapa.c
```

No usa bibliotecas externas: solo C estándar.

## Ejecutar

Hay que correrlo **desde la carpeta del proyecto**, porque lee `data/lugares.txt`.

```
./calabozo          (Linux)
.\calabozo.exe      (Windows)
```

## Cómo se juega

1. **Nueva partida:** se elige la cantidad de lugares (100 a 200) y la densidad
   de portales (muy escasa, escasa, normal, densa, muy densa).
2. Cada turno se ve el lugar actual (bienestar, proyectos dañinos, actores),
   la salud del mundo y la salud de la banda. Opciones:
   - **1. Moverse:** mapa con los 15 lugares más cercanos y sus caminos más
     baratos; el `!` marca el lugar recomendado. Cada portal cruzado gasta salud
     y al llegar los actores del lugar atacan.
   - **2. Hacer una tarea:** detener un proyecto, expulsar un actor o recuperar salud.
   - **3. Misiones:** 5 misiones con su costo; la banda viaja por el camino más corto.
   - **4. Ver banda**, **5. Guardar** (en `partida.txt`), **6. Volver al menú**.
3. Al final de cada turno los proyectos bajan el bienestar del mundo, sale de la
   banda quien llegue a salud 0 y puede llegar una persona extra (se acepta o no).
4. La partida termina cuando la banda se queda sin personas.

## Estructuras de datos y algoritmos

| Qué | Dónde | Para qué |
|---|---|---|
| Grafo dirigido con pesos (matriz de adyacencia) | `grafo.c` | El mundo: `costos[i][j]` es el costo del portal i → j |
| Lista enlazada | `lista.c` | Tareas de cada persona; actores y proyectos de cada lugar |
| Pila | `pila.c` | Orden de Kosaraju y reconstruir el camino de Dijkstra |
| Montículo de mínimos (min-heap) | `monticulo.c` | Elegir el lugar más cercano en Dijkstra |
| Union-Find | `unionfind.c` | Detectar ciclos en Kruskal |
| DFS y Kosaraju | `algoritmos.c` (secciones 1 y 2) | Componentes fuertemente conexas |
| Kruskal (árbol de expansión mínima) | `algoritmos.c` (sección 4) | Unir las componentes con los portales más baratos |
| Dijkstra | `algoritmos.c` (sección 5) | Camino más corto, 15 más cercanos y camino a misiones |
| Insertion sort / selection | `algoritmos.c` | Ordenar candidatos de Kruskal / elegir los 15 más cercanos |
| Bresenham | `mapa.c` | Dibujar las líneas del mapa en la terminal |

## Funcionalidad adicional

1. **Interfaz en la terminal:** colores por estado, barras de salud y un mapa de
   los 15 lugares más cercanos con los caminos más baratos de Dijkstra.
2. **Recomendación:** el mapa marca con `!` el lugar en peor estado donde la
   banda puede hacer algo útil, y explica por qué.

## Archivos

- `src/`, `include/`: código fuente y encabezados.
- `data/lugares.txt`: 200 lugares de Costa Rica.
- `partida.txt`: partida guardada (se crea al guardar).
