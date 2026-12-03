#include <stdlib.h>   // rand
#include "partida.h"
#include "catalogo.h"

void partida_liberar(struct Partida *p) {
    int i;
    for (i = 0; i < p->mundo.n; i++)
        lugar_liberar(&p->mundo.lugares[i]);
    banda_liberar(&p->banda);
}

int partida_salud_mundo(const struct Partida *p) {
    int i, total = 0;
    if (p->mundo.n == 0) return 0;
    for (i = 0; i < p->mundo.n; i++)
        total += p->mundo.lugares[i].bienestar;
    return total / p->mundo.n;
}

/* =====================================================
 * MISIONES
 * Cada misión es "hacer la tarea T en el lugar L", donde
 * L tiene un proyecto dañino que T resuelve o un actor que
 * T expulsa. Ej: "Parque eólico en La Cangreja".
 * ===================================================== */

// Busca la tarea que resuelve el proyecto o expulsa al actor
static int tarea_para(int proyecto, int actor) {
    int t;
    for (t = 0; t < NUM_TAREAS; t++) {
        if (proyecto != NINGUNO && TAREAS[t].resuelve_proyecto == proyecto) return t;
        if (actor != NINGUNO && TAREAS[t].expulsa_actor == actor) return t;
    }
    return NINGUNO;
}

static int lugar_ya_usado(const struct Partida *p, int lugar) {
    int i;
    for (i = 0; i < p->num_misiones; i++)
        if (p->misiones[i].lugar == lugar) return 1;
    return 0;
}

// Intenta crear una misión en un lugar al azar.
// Si solo_posibles es 1, solo acepta tareas que la banda sepa hacer.
static int intentar_mision(struct Partida *p, int solo_posibles) {
    int lugar, id, tarea;
    struct Lugar *l;

    lugar = rand() % p->mundo.n;
    l = &p->mundo.lugares[lugar];
    if (lugar == p->banda.ubicacion || lugar_ya_usado(p, lugar)) return 0;

    // Mitad de las veces un proyecto dañino, mitad un actor
    if (rand() % 2 == 0 && l->proyectos.cantidad > 0) {
        lista_obtener(&l->proyectos, rand() % l->proyectos.cantidad, &id);
        tarea = tarea_para(id, NINGUNO);
    } else if (l->actores.cantidad > 0) {
        lista_obtener(&l->actores, rand() % l->actores.cantidad, &id);
        tarea = tarea_para(NINGUNO, id);
    } else {
        return 0;
    }
    if (tarea == NINGUNO) return 0;
    if (solo_posibles && !banda_puede_hacer(&p->banda, tarea)) return 0;

    p->misiones[p->num_misiones].tarea = tarea;
    p->misiones[p->num_misiones].lugar = lugar;
    p->misiones[p->num_misiones].completada = 0;
    p->num_misiones++;
    return 1;
}

// 3 misiones que la banda puede hacer y 2 cualesquiera
// (para estas, hay que esperar a alguien con esa profesión)
void misiones_generar(struct Partida *p) {
    int intentos;

    p->num_misiones = 0;
    for (intentos = 0; intentos < 10000 && p->num_misiones < 3; intentos++)
        intentar_mision(p, 1);
    for (intentos = 0; intentos < 10000 && p->num_misiones < MAX_MISIONES; intentos++)
        intentar_mision(p, 0);
}

// ¿Alguna persona activa sabe hacer esa tarea?
int banda_puede_hacer(const struct Banda *b, int tarea) {
    int i;
    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa && lista_contiene(&b->personas[i].tareas, tarea))
            return 1;
    return 0;
}

// Marca como completada la misión que coincida.
// Devuelve su índice, o -1 si no había ninguna.
int misiones_completar(struct Partida *p, int tarea, int lugar) {
    int i;
    for (i = 0; i < p->num_misiones; i++)
        if (!p->misiones[i].completada &&
            p->misiones[i].tarea == tarea && p->misiones[i].lugar == lugar) {
            p->misiones[i].completada = 1;
            return i;
        }
    return -1;
}
