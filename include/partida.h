/*
 * partida.h
 * Todo el estado de una partida: el mundo, la banda,
 * las misiones y el turno. Es lo que se guarda y se carga.
 */

#ifndef PARTIDA_H
#define PARTIDA_H

#include "grafo.h"
#include "banda.h"

#define MAX_MISIONES 5

struct Mision {
    int tarea;          // id en TAREAS que hay que hacer
    int lugar;          // dónde hay que hacerla
    int completada;
};

struct Partida {
    struct Grafo mundo;
    struct Banda banda;
    struct Mision misiones[MAX_MISIONES];
    int num_misiones;
    int turno;
};

void partida_liberar(struct Partida *p);
int  partida_salud_mundo(const struct Partida *p);   // promedio de bienestar

/* ---------- Misiones ---------- */
void misiones_generar(struct Partida *p);
int  banda_puede_hacer(const struct Banda *b, int tarea);
int  misiones_completar(struct Partida *p, int tarea, int lugar);

#endif
