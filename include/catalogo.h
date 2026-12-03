/*
 * catalogo.h
 * Datos fijos del juego: tareas, profesiones, actores,
 * proyectos dañinos y nombres de personas.
 * Todos los números del juego (daños, curas, salud inicial)
 * están en catalogo.c: equilibrar el juego es cambiarlos ahí.
 */

#ifndef CATALOGO_H
#define CATALOGO_H

#define NUM_PROFESIONES 10
#define NUM_TAREAS 16
#define NUM_ACTORES 6
#define NUM_PROYECTOS 6
#define NUM_NOMBRES 20
#define TAREAS_POR_PROFESION 3
#define NINGUNO -1

enum TipoTarea { RESOLVER, RECUPERAR };

struct Tarea {
    const char *nombre;
    enum TipoTarea tipo;
    int resuelve_proyecto;   // id del proyecto que elimina, o NINGUNO
    int expulsa_actor;       // id del actor que expulsa, o NINGUNO
    int bienestar;           // cuánto sube al lugar
    int salud_fisica;        // cuánto recupera la banda
    int salud_mental;
};

struct Profesion {
    const char *nombre;
    int salud_fisica, salud_mental;          // valores iniciales
    int tareas[TAREAS_POR_PROFESION];        // ids en TAREAS
};

struct Actor {
    const char *nombre;
    int dano_fisico, dano_mental;            // daño a cada persona
};

struct Proyecto {
    const char *nombre;
    int dano_bienestar;                      // cuánto baja por turno
};

// Definidos en catalogo.c
extern const struct Tarea     TAREAS[NUM_TAREAS];
extern const struct Profesion PROFESIONES[NUM_PROFESIONES];
extern const struct Actor     ACTORES[NUM_ACTORES];
extern const struct Proyecto  PROYECTOS[NUM_PROYECTOS];
extern const char *const      NOMBRES_PERSONAS[NUM_NOMBRES];

#endif
