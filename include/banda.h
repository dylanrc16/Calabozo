/*
 * banda.h
 * La banda: 3 personas (4 si llega una persona extra temporal),
 * cada una con profesión, salud física, salud mental y su
 * lista de tareas (lista enlazada de ids en TAREAS).
 */

#ifndef BANDA_H
#define BANDA_H

#include "lista.h"

#define MAX_BANDA 4
#define BANDA_INICIAL 3
#define LARGO_NOMBRE_PERSONA 32
#define SALUD_MAXIMA 100

struct Persona {
    char nombre[LARGO_NOMBRE_PERSONA];
    int profesion;                  // id en PROFESIONES
    int salud_fisica, salud_mental;
    struct Lista tareas;            // ids en TAREAS
    int activa;                     // 0 si abandonó o no existe
};

struct Banda {
    struct Persona personas[MAX_BANDA];
    int ubicacion;                  // lugar donde está
    int turnos_extra;               // turnos que le quedan a la 4ta persona (0 = no hay)
};

void banda_crear(struct Banda *b, int ubicacion);
int  banda_activos(const struct Banda *b);
void banda_usar_portal(struct Banda *b, int costo);
void banda_recibir_ataque(struct Banda *b, int actor);
void banda_recuperar(struct Banda *b, int fisica, int mental);
void banda_generar_extra(const struct Banda *b, struct Persona *p);
void banda_agregar_extra(struct Banda *b, struct Persona *p, int turnos);
int  banda_pasar_turno(struct Banda *b);
void banda_liberar(struct Banda *b);

#endif
