#ifndef LUGAR_H
#define LUGAR_H

#include "lista.h"

#define LARGO_NOMBRE 64

struct Lugar {
    char nombre[LARGO_NOMBRE];
    int bienestar;             // 0 a 100
    struct Lista actores;      // ids en ACTORES
    struct Lista proyectos;    // ids en PROYECTOS
};

void lugar_inicializar(struct Lugar *l, const char *nombre);
void lugar_poblar(struct Lugar *l);           // 0-2 actores y 0-2 proyectos al azar
const char *lugar_estado(int bienestar);      // "Crítico", "Malo", "Estable", "Bueno"
void lugar_avanzar_turno(struct Lugar *l);    // los proyectos bajan el bienestar
void lugar_liberar(struct Lugar *l);

#endif
