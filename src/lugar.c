#include <stdlib.h>   // rand
#include <string.h>
#include "lugar.h"
#include "catalogo.h"

void lugar_inicializar(struct Lugar *l, const char *nombre) {
    strncpy(l->nombre, nombre, LARGO_NOMBRE - 1);
    l->nombre[LARGO_NOMBRE - 1] = '\0';
    l->bienestar = 50;
    lista_inicializar(&l->actores);
    lista_inicializar(&l->proyectos);
}

// Agrega "cantidad" ids distintos al azar entre 0 y total-1
static void agregar_al_azar(struct Lista *lista, int cantidad, int total) {
    int id;
    while (lista->cantidad < cantidad) {
        id = rand() % total;
        if (!lista_contiene(lista, id))
            lista_agregar(lista, id);
    }
}

void lugar_poblar(struct Lugar *l) {
    agregar_al_azar(&l->proyectos, rand() % 3, NUM_PROYECTOS);
    agregar_al_azar(&l->actores,   rand() % 3, NUM_ACTORES);

    // Más proyectos dañinos = empieza peor
    l->bienestar = 60 - 12 * l->proyectos.cantidad;
}

const char *lugar_estado(int bienestar) {
    if (bienestar < 25) return "Crítico";
    if (bienestar < 50) return "Malo";
    if (bienestar < 75) return "Estable";
    return "Bueno";
}

void lugar_avanzar_turno(struct Lugar *l) {
    int i, id;
    for (i = 0; lista_obtener(&l->proyectos, i, &id); i++)
        l->bienestar -= PROYECTOS[id].dano_bienestar;
    if (l->bienestar < 0) l->bienestar = 0;
}

void lugar_liberar(struct Lugar *l) {
    lista_liberar(&l->actores);
    lista_liberar(&l->proyectos);
}
