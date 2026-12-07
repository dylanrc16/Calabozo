#include <stdio.h>
#include <string.h>
#include "mapa.h"
#include "consola.h"

#define ANCHO_MAPA 61
#define ALTO_MAPA 21
#define MAX_VISIBLES 15

// Cada casilla guarda un carácter (puede ser UTF-8, como "·") y su color
struct Casilla {
    char texto[5];
    const char *color;
    int ocupada;        // 1 si es parte de una etiqueta: las líneas no la pisan
};

static struct Casilla mapa[ALTO_MAPA][ANCHO_MAPA];

// Centro (la banda) y posiciones fijas de los 15 lugares:
// 6 en el anillo de adentro y 9 en el de afuera.
// Se calcularon una vez con seno y coseno; así no hace falta math.h.
static const int CENTRO_X = 30, CENTRO_Y = 10;
static const int POS_X[MAX_VISIBLES] = {30, 43, 43, 30, 17, 17,
                                        39, 53, 57, 47, 30, 13, 3, 7, 21};
static const int POS_Y[MAX_VISIBLES] = { 5,  8, 12, 15, 13,  8,
                                         2,  6, 12, 17, 19, 17, 12, 5,  2};

static void poner(int x, int y, const char *texto, const char *color) {
    if (x < 0 || x >= ANCHO_MAPA || y < 0 || y >= ALTO_MAPA) return;
    strncpy(mapa[y][x].texto, texto, sizeof(mapa[y][x].texto) - 1);
    mapa[y][x].texto[sizeof(mapa[y][x].texto) - 1] = '\0';
    mapa[y][x].color = color;
}

static void ocupar(int x, int y, const char *texto, const char *color) {
    poner(x, y, texto, color);
    if (x >= 0 && x < ANCHO_MAPA && y >= 0 && y < ALTO_MAPA)
        mapa[y][x].ocupada = 1;
}

// Línea punteada entre dos puntos (algoritmo de Bresenham: solo enteros).
// No pisa casillas que ya tienen algo (las etiquetas de los lugares).
static void linea(int x0, int y0, int x1, int y1) {
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;   // negativo
    int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int error = dx + dy, e2;

    while (1) {
        if (!mapa[y0][x0].ocupada)
            poner(x0, y0, "·", GRIS);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * error;
        if (e2 >= dy) { error += dy; x0 += sx; }
        if (e2 <= dx) { error += dx; y0 += sy; }
    }
}

// Etiqueta de un lugar: "[12]" con el color de su bienestar
static void etiqueta(int x, int y, int numero, int bienestar) {
    char texto[8];
    int i;
    sprintf(texto, "[%2d]", numero);
    for (i = 0; texto[i]; i++) {
        char c[2] = {texto[i], '\0'};
        ocupar(x - 2 + i, y, c, consola_color_estado(bienestar));
    }
}

void mapa_mostrar(const struct Grafo *g, int origen, const int dist[],
                  const int anterior[], const int cercanos[], int cuantos,
                  int recomendado) {
    int x, y, i, j, padre, px, py;

    if (cuantos > MAX_VISIBLES) cuantos = MAX_VISIBLES;

    // 1. Mapa vacío
    for (y = 0; y < ALTO_MAPA; y++)
        for (x = 0; x < ANCHO_MAPA; x++) {
            poner(x, y, " ", NORMAL);
            mapa[y][x].ocupada = 0;
        }

    // 2. Etiquetas: la banda y los lugares
    ocupar(CENTRO_X - 1, CENTRO_Y, "(", AZUL);
    ocupar(CENTRO_X,     CENTRO_Y, "B", AZUL);
    ocupar(CENTRO_X + 1, CENTRO_Y, ")", AZUL);
    for (i = 0; i < cuantos; i++)
        etiqueta(POS_X[i], POS_Y[i], i + 1, g->lugares[cercanos[i]].bienestar);
    if (recomendado >= 0 && recomendado < cuantos)
        ocupar(POS_X[recomendado] + 2, POS_Y[recomendado], "!", MAGENTA NEGRITA);

    // 3. Líneas: cada lugar se une con el lugar desde donde Dijkstra
    //    llega a él (anterior[]). Así se ve el árbol de caminos más cortos.
    for (i = 0; i < cuantos; i++) {
        padre = anterior[cercanos[i]];
        px = CENTRO_X;
        py = CENTRO_Y;
        for (j = 0; j < cuantos; j++)
            if (cercanos[j] == padre) {
                px = POS_X[j];
                py = POS_Y[j];
            }
        linea(px, py, POS_X[i], POS_Y[i]);
    }

    // 4. Imprimir el mapa
    printf("\n");
    for (y = 0; y < ALTO_MAPA; y++) {
        printf("  ");
        for (x = 0; x < ANCHO_MAPA; x++)
            printf("%s%s" NORMAL, mapa[y][x].color, mapa[y][x].texto);
        printf("\n");
    }

    // 5. Leyenda: qué es cada número
    printf("\n  " AZUL "(B)" NORMAL " Banda en %s\n", g->lugares[origen].nombre);
    for (i = 0; i < cuantos; i++) {
        const struct Lugar *l = &g->lugares[cercanos[i]];
        printf("  %s[%2d]" NORMAL " ", consola_color_estado(l->bienestar), i + 1);
        consola_columna(l->nombre, 26);
        printf("costo %3d   %s%s" NORMAL "%s\n", dist[cercanos[i]],
               consola_color_estado(l->bienestar), lugar_estado(l->bienestar),
               i == recomendado ? MAGENTA NEGRITA "  ! recomendado" NORMAL : "");
    }
    printf("  " GRIS "··· caminos más baratos (Dijkstra)   "
           NORMAL "colores: " ROJO "crítico " AMARILLO "malo " CIAN "estable " VERDE "bueno" NORMAL "\n");
}
