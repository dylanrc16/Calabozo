#include <stdio.h>
#include <string.h>
#include "guardado.h"

/*
 * Formato del archivo (texto, una cosa por línea):
 *   CALABOZO 1
 *   turno num_lugares
 *   por cada lugar:  nombre
 *                    bienestar cant_actores a1 a2.. cant_proyectos p1 p2..
 *   matriz de costos: num_lugares filas de num_lugares números
 *   ubicacion turnos_extra
 *   por cada persona (4): nombre
 *                         activa profesion fisica mental cant_tareas t1 t2..
 *   num_misiones
 *   por cada misión: tarea lugar completada
 */

static void escribir_lista(FILE *f, const struct Lista *l) {
    int i, dato;
    fprintf(f, " %d", l->cantidad);
    for (i = 0; lista_obtener(l, i, &dato); i++)
        fprintf(f, " %d", dato);
}

static int leer_lista(FILE *f, struct Lista *l) {
    int cantidad, i, dato;
    lista_inicializar(l);
    if (fscanf(f, "%d", &cantidad) != 1) return 0;
    for (i = 0; i < cantidad; i++) {
        if (fscanf(f, "%d", &dato) != 1) return 0;
        lista_agregar(l, dato);
    }
    return 1;
}

// Lee una línea completa (los nombres tienen espacios)
static int leer_linea(FILE *f, char *destino, int largo) {
    int c;
    // saltar el fin de línea que dejó el último fscanf
    while ((c = fgetc(f)) == '\n' || c == '\r')
        ;
    if (c == EOF) return 0;
    ungetc(c, f);
    if (fgets(destino, largo, f) == NULL) return 0;
    destino[strcspn(destino, "\r\n")] = '\0';
    return 1;
}

int guardar_partida(const struct Partida *p, const char *ruta) {
    FILE *f = fopen(ruta, "w");
    int i, j;
    const struct Persona *per;

    if (f == NULL) return 0;

    fprintf(f, "CALABOZO 1\n%d %d\n", p->turno, p->mundo.n);

    for (i = 0; i < p->mundo.n; i++) {
        const struct Lugar *l = &p->mundo.lugares[i];
        fprintf(f, "%s\n%d", l->nombre, l->bienestar);
        escribir_lista(f, &l->actores);
        escribir_lista(f, &l->proyectos);
        fprintf(f, "\n");
    }

    for (i = 0; i < p->mundo.n; i++) {
        for (j = 0; j < p->mundo.n; j++)
            fprintf(f, "%d ", p->mundo.costos[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "%d %d\n", p->banda.ubicacion, p->banda.turnos_extra);
    for (i = 0; i < MAX_BANDA; i++) {
        per = &p->banda.personas[i];
        fprintf(f, "%s\n%d %d %d %d", per->activa ? per->nombre : "-",
                per->activa, per->profesion, per->salud_fisica, per->salud_mental);
        escribir_lista(f, &per->tareas);
        fprintf(f, "\n");
    }

    fprintf(f, "%d\n", p->num_misiones);
    for (i = 0; i < p->num_misiones; i++)
        fprintf(f, "%d %d %d\n", p->misiones[i].tarea,
                p->misiones[i].lugar, p->misiones[i].completada);

    fclose(f);
    return 1;
}

// Deja la partida lista para usar. Devuelve 0 si el archivo está mal.
// Si falla, la partida queda vacía (nada que liberar).
int cargar_partida(struct Partida *p, const char *ruta) {
    FILE *f = fopen(ruta, "r");
    char encabezado[32], nombre[LARGO_NOMBRE];
    int version, n, i, j, ok = 1;
    struct Persona *per;

    if (f == NULL) return 0;

    if (fscanf(f, "%31s %d", encabezado, &version) != 2 ||
        strcmp(encabezado, "CALABOZO") != 0 ||
        fscanf(f, "%d %d", &p->turno, &n) != 2 || n < 1 || n > MAX_LUGARES) {
        fclose(f);
        return 0;
    }

    grafo_inicializar(&p->mundo, n);
    for (i = 0; i < n; i++)          // listas vacías, por si algo falla
        lugar_inicializar(&p->mundo.lugares[i], "");
    for (i = 0; i < MAX_BANDA; i++) {
        p->banda.personas[i].activa = 0;
        lista_inicializar(&p->banda.personas[i].tareas);
    }

    for (i = 0; i < n && ok; i++) {
        struct Lugar *l = &p->mundo.lugares[i];
        ok = leer_linea(f, nombre, sizeof(nombre)) &&
             fscanf(f, "%d", &l->bienestar) == 1 &&
             leer_lista(f, &l->actores) && leer_lista(f, &l->proyectos);
        if (ok) {
            strncpy(l->nombre, nombre, LARGO_NOMBRE - 1);
            l->nombre[LARGO_NOMBRE - 1] = '\0';
        }
    }

    for (i = 0; i < n && ok; i++)
        for (j = 0; j < n && ok; j++)
            ok = fscanf(f, "%d", &p->mundo.costos[i][j]) == 1;

    ok = ok && fscanf(f, "%d %d", &p->banda.ubicacion, &p->banda.turnos_extra) == 2;

    for (i = 0; i < MAX_BANDA && ok; i++) {
        per = &p->banda.personas[i];
        ok = leer_linea(f, nombre, sizeof(nombre)) &&
             fscanf(f, "%d %d %d %d", &per->activa, &per->profesion,
                    &per->salud_fisica, &per->salud_mental) == 4 &&
             leer_lista(f, &per->tareas);
        if (ok) {
            strncpy(per->nombre, nombre, LARGO_NOMBRE_PERSONA - 1);
            per->nombre[LARGO_NOMBRE_PERSONA - 1] = '\0';
        }
    }

    ok = ok && fscanf(f, "%d", &p->num_misiones) == 1 &&
         p->num_misiones >= 0 && p->num_misiones <= MAX_MISIONES;
    for (i = 0; i < p->num_misiones && ok; i++)
        ok = fscanf(f, "%d %d %d", &p->misiones[i].tarea,
                    &p->misiones[i].lugar, &p->misiones[i].completada) == 3;

    fclose(f);
    if (!ok) {
        partida_liberar(p);
        p->mundo.n = 0;
    }
    return ok;
}
