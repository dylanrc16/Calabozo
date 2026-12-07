/*
 * mapa.h
 * Mapa en la terminal: la banda al centro y los 15 lugares
 * más cercanos alrededor (los más cercanos en el anillo de
 * adentro). Las líneas son los caminos de Dijkstra.
 * El lugar recomendado (si hay) se marca con "!".
 */

#ifndef MAPA_H
#define MAPA_H

#include "grafo.h"

// recomendado: posición en cercanos[] del lugar recomendado, o -1
void mapa_mostrar(const struct Grafo *g, int origen, const int dist[],
                  const int anterior[], const int cercanos[], int cuantos,
                  int recomendado);

#endif
