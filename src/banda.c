#include <stdlib.h>   // rand
#include <string.h>
#include "banda.h"
#include "catalogo.h"

// Deja un valor de salud entre 0 y SALUD_MAXIMA
static int limitar(int valor) {
    if (valor < 0) return 0;
    if (valor > SALUD_MAXIMA) return SALUD_MAXIMA;
    return valor;
}

// Elige un nombre al azar que nadie activo de la banda tenga
static const char *nombre_libre(const struct Banda *b) {
    const char *nombre;
    int i, repetido;
    do {
        nombre = NOMBRES_PERSONAS[rand() % NUM_NOMBRES];
        repetido = 0;
        for (i = 0; i < MAX_BANDA; i++)
            if (b->personas[i].activa &&
                strcmp(b->personas[i].nombre, nombre) == 0)
                repetido = 1;
    } while (repetido);
    return nombre;
}

// Llena una persona según su profesión
static void persona_crear(struct Persona *p, int profesion, const char *nombre) {
    int i;
    const struct Profesion *prof = &PROFESIONES[profesion];

    strncpy(p->nombre, nombre, LARGO_NOMBRE_PERSONA - 1);
    p->nombre[LARGO_NOMBRE_PERSONA - 1] = '\0';
    p->profesion = profesion;
    p->salud_fisica = prof->salud_fisica;
    p->salud_mental = prof->salud_mental;
    p->activa = 1;

    lista_inicializar(&p->tareas);
    for (i = 0; i < TAREAS_POR_PROFESION; i++)
        lista_agregar(&p->tareas, prof->tareas[i]);
}

void banda_crear(struct Banda *b, int ubicacion) {
    int usadas[NUM_PROFESIONES] = {0};
    int i, prof;

    for (i = 0; i < MAX_BANDA; i++)
        b->personas[i].activa = 0;     // nadie todavía

    for (i = 0; i < BANDA_INICIAL; i++) {
        do {
            prof = rand() % NUM_PROFESIONES;   // profesiones distintas
        } while (usadas[prof]);
        usadas[prof] = 1;
        persona_crear(&b->personas[i], prof, nombre_libre(b));
    }

    // El espacio de la persona extra empieza vacío
    lista_inicializar(&b->personas[MAX_BANDA - 1].tareas);

    b->ubicacion = ubicacion;
    b->turnos_extra = 0;
}

int banda_activos(const struct Banda *b) {
    int i, total = 0;
    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa) total++;
    return total;
}

// El portal desgasta: todo el costo en lo físico, la mitad en lo mental
void banda_usar_portal(struct Banda *b, int costo) {
    int i;
    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa) {
            b->personas[i].salud_fisica = limitar(b->personas[i].salud_fisica - costo);
            b->personas[i].salud_mental = limitar(b->personas[i].salud_mental - costo / 2);
        }
}

void banda_recibir_ataque(struct Banda *b, int actor) {
    int i;
    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa) {
            b->personas[i].salud_fisica =
                limitar(b->personas[i].salud_fisica - ACTORES[actor].dano_fisico);
            b->personas[i].salud_mental =
                limitar(b->personas[i].salud_mental - ACTORES[actor].dano_mental);
        }
}

void banda_recuperar(struct Banda *b, int fisica, int mental) {
    int i;
    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa) {
            b->personas[i].salud_fisica = limitar(b->personas[i].salud_fisica + fisica);
            b->personas[i].salud_mental = limitar(b->personas[i].salud_mental + mental);
        }
}

// Crea una posible persona extra (la profesión puede repetirse).
// Si la banda no la acepta, hay que llamar lista_liberar(&p->tareas).
void banda_generar_extra(const struct Banda *b, struct Persona *p) {
    persona_crear(p, rand() % NUM_PROFESIONES, nombre_libre(b));
}

// La persona pasa a la banda: su lista de tareas ahora es de la banda
void banda_agregar_extra(struct Banda *b, struct Persona *p, int turnos) {
    lista_liberar(&b->personas[MAX_BANDA - 1].tareas);
    b->personas[MAX_BANDA - 1] = *p;
    b->turnos_extra = turnos;
    lista_inicializar(&p->tareas);   // p ya no es dueña de la lista
}

// Descuenta turnos de la persona extra y saca a quien llegó a 0.
// Devuelve cuántas personas dejaron la banda en este turno.
int banda_pasar_turno(struct Banda *b) {
    int i, se_fueron = 0;
    struct Persona *extra = &b->personas[MAX_BANDA - 1];

    if (b->turnos_extra > 0) {
        b->turnos_extra--;
        if (b->turnos_extra == 0 && extra->activa) {
            extra->activa = 0;
            lista_liberar(&extra->tareas);
            se_fueron++;
        }
    }

    for (i = 0; i < MAX_BANDA; i++)
        if (b->personas[i].activa &&
            (b->personas[i].salud_fisica == 0 || b->personas[i].salud_mental == 0)) {
            b->personas[i].activa = 0;
            se_fueron++;
        }
    return se_fueron;
}

void banda_liberar(struct Banda *b) {
    int i;
    for (i = 0; i < MAX_BANDA; i++)
        lista_liberar(&b->personas[i].tareas);
}
