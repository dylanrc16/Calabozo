/*
 * guardado.h
 * Guardar y cargar la partida en un archivo de texto.
 */

#ifndef GUARDADO_H
#define GUARDADO_H

#include "partida.h"

int guardar_partida(const struct Partida *p, const char *ruta);
int cargar_partida(struct Partida *p, const char *ruta);

#endif
