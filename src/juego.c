#include <stdio.h>
#include <stdlib.h>   // rand
#include <string.h>
#include "juego.h"
#include "partida.h"
#include "algoritmos.h"
#include "catalogo.h"
#include "guardado.h"
#include "consola.h"
#include "mapa.h"

#define ARCHIVO_LUGARES "data/lugares.txt"
#define ARCHIVO_PARTIDA "partida.txt"
#define CERCANOS 15
#define PROB_EXTRA 10          // % de probabilidad por turno de que llegue alguien
#define TURNOS_EXTRA 5         // cuántos turnos se queda la persona extra
#define ANCHO 64               // ancho de títulos y líneas

static struct Partida partida; // ~300 KB: global, nunca en la pila
static int hay_partida = 0;
static int fin_entrada = 0;    // se acabó la entrada (Ctrl+Z / Ctrl+D)

/* =====================================================
 * ENTRADA Y SALIDA
 * ===================================================== */

// Lee un número entre min y max. Repite hasta que sea válido.
static int leer_entero(const char *mensaje, int min, int max) {
    char linea[64];
    int valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {   // fin de entrada
            fin_entrada = 1;
            return min;
        }
        if (sscanf(linea, "%d", &valor) == 1 && valor >= min && valor <= max)
            return valor;
        printf(ROJO "  Opción inválida (entre %d y %d).\n" NORMAL, min, max);
    }
}

static int leer_si_no(const char *mensaje) {
    char linea[16];
    printf("%s", mensaje);
    if (fgets(linea, sizeof(linea), stdin) == NULL) {
        fin_entrada = 1;
        return 0;
    }
    return linea[0] == 's' || linea[0] == 'S';
}

// "Crítico", "Malo"... con su color
static void imprimir_estado(int bienestar) {
    printf("%s%s" NORMAL, consola_color_estado(bienestar), lugar_estado(bienestar));
}

static const char *nombre_lugar(int i) {
    return partida.mundo.lugares[i].nombre;
}

/* =====================================================
 * MOSTRAR INFORMACIÓN
 * ===================================================== */

// Resumen corto de la banda: una barra por persona
static void mostrar_resumen_banda(void) {
    int i;
    const struct Persona *p;
    for (i = 0; i < MAX_BANDA; i++) {
        p = &partida.banda.personas[i];
        if (!p->activa) continue;
        printf("  ");
        consola_columna(p->nombre, 10);
        printf("física ");
        consola_barra(p->salud_fisica, 100, 10);
        printf("   mental ");
        consola_barra(p->salud_mental, 100, 10);
        printf("\n");
    }
}

static void mostrar_lugar_actual(void) {
    const struct Lugar *l = &partida.mundo.lugares[partida.banda.ubicacion];
    int i, id;
    char titulo[64];

    printf("\n");
    sprintf(titulo, "TURNO %d", partida.turno);
    consola_titulo(titulo, ANCHO);

    printf("Salud del mundo  ");
    consola_barra(partida_salud_mundo(&partida), 100, 20);
    printf("\n\n" NEGRITA "%s" NORMAL "\n", l->nombre);
    printf("  Bienestar      ");
    consola_barra(l->bienestar, 100, 20);
    printf("  ");
    imprimir_estado(l->bienestar);

    printf("\n  Proyectos      ");
    if (l->proyectos.cantidad == 0) printf(GRIS "ninguno" NORMAL);
    for (i = 0; lista_obtener(&l->proyectos, i, &id); i++)
        printf(MAGENTA "[%s] " NORMAL, PROYECTOS[id].nombre);

    printf("\n  Actores        ");
    if (l->actores.cantidad == 0) printf(GRIS "ninguno" NORMAL);
    for (i = 0; lista_obtener(&l->actores, i, &id); i++)
        printf(ROJO "[%s] " NORMAL, ACTORES[id].nombre);
    printf("\n\n");

    mostrar_resumen_banda();
}

static void mostrar_banda(void) {
    int i, j, t;
    const struct Persona *p;

    printf("\n");
    consola_titulo("LA BANDA", ANCHO);
    for (i = 0; i < MAX_BANDA; i++) {
        p = &partida.banda.personas[i];
        if (!p->activa) continue;
        printf(NEGRITA "  %s" NORMAL " - %s", p->nombre, PROFESIONES[p->profesion].nombre);
        if (i == MAX_BANDA - 1)
            printf(AMARILLO "  (se va en %d turnos)" NORMAL, partida.banda.turnos_extra);
        printf("\n    física ");
        consola_barra(p->salud_fisica, 100, 20);
        printf("\n    mental ");
        consola_barra(p->salud_mental, 100, 20);
        printf("\n    Tareas:");
        for (j = 0; lista_obtener(&p->tareas, j, &t); j++)
            printf(CIAN " [%s]" NORMAL, TAREAS[t].nombre);
        printf("\n");
    }
}

static void mostrar_misiones(const int dist[]) {
    int i;
    const struct Mision *m;

    printf("\n");
    consola_titulo("MISIONES", ANCHO);
    for (i = 0; i < partida.num_misiones; i++) {
        m = &partida.misiones[i];
        printf("  %d. ", i + 1);
        consola_columna(TAREAS[m->tarea].nombre, 30);
        printf("en ");
        consola_columna(nombre_lugar(m->lugar), 26);
        if (m->completada)
            printf(VERDE "✔ COMPLETADA" NORMAL "\n");
        else
            printf("costo %3d  %s\n", dist[m->lugar],
                   banda_puede_hacer(&partida.banda, m->tarea)
                       ? VERDE "✔ la banda puede hacerla" NORMAL
                       : ROJO "✘ nadie en la banda sabe hacerla" NORMAL);
    }
}

/* =====================================================
 * ACCIONES DEL TURNO
 * ===================================================== */

// Lo que pasa al llegar a un lugar: ataques y apoyo de la comunidad
static void llegar_a_lugar(int destino) {
    struct Lugar *l = &partida.mundo.lugares[destino];
    int i, id, veces;

    partida.banda.ubicacion = destino;
    printf("\nLlegaron a " NEGRITA "%s" NORMAL ".\n", l->nombre);

    veces = (l->bienestar < 25) ? 2 : 1;   // en lugares críticos atacan más
    for (i = 0; lista_obtener(&l->actores, i, &id); i++) {
        printf(ROJO "  ⚠ ¡%s ataca a la banda!%s" NORMAL "\n", ACTORES[id].nombre,
               veces == 2 ? " (con fuerza: el lugar está en crisis)" : "");
        banda_recibir_ataque(&partida.banda, id);
        if (veces == 2) banda_recibir_ataque(&partida.banda, id);
    }
    if (l->bienestar >= 75) {
        printf(VERDE "  ♥ La comunidad los recibe bien: +5 de salud." NORMAL "\n");
        banda_recuperar(&partida.banda, 5, 5);
    }
}

// Recorre el camino de Dijkstra portal por portal
static void viajar(const int anterior[], int destino) {
    int camino[MAX_LUGARES], largo, i, costo;

    largo = dijkstra_camino(anterior, partida.banda.ubicacion, destino, camino);
    if (largo < 2) {
        printf("  No hay camino.\n");
        return;
    }
    printf("\nCamino: ");
    for (i = 0; i < largo; i++)
        printf("%s%s", nombre_lugar(camino[i]), i < largo - 1 ? CIAN " → " NORMAL : "\n");

    for (i = 0; i + 1 < largo; i++) {
        costo = partida.mundo.costos[camino[i]][camino[i + 1]];
        banda_usar_portal(&partida.banda, costo);
    }
    llegar_a_lugar(destino);
}

/* =====================================================
 * RECOMENDACIÓN (parte 2 de la funcionalidad extra)
 * Entre los lugares cercanos, recomienda el que está en
 * peor estado y donde la banda SÍ puede hacer algo
 * (detener un proyecto o expulsar un actor).
 * Si empatan en bienestar, gana el más barato de llegar.
 * ===================================================== */

// ¿Qué puede resolver la banda en este lugar? Devuelve la tarea o NINGUNO.
static int tarea_util_en(const struct Lugar *l) {
    int t;
    for (t = 0; t < NUM_TAREAS; t++) {
        if (!banda_puede_hacer(&partida.banda, t)) continue;
        if (TAREAS[t].resuelve_proyecto != NINGUNO &&
            lista_contiene(&l->proyectos, TAREAS[t].resuelve_proyecto))
            return t;
        if (TAREAS[t].expulsa_actor != NINGUNO &&
            lista_contiene(&l->actores, TAREAS[t].expulsa_actor))
            return t;
    }
    return NINGUNO;
}

// Devuelve la posición en cercanos[] del lugar recomendado, o -1
static int recomendar_lugar(const int dist[], const int cercanos[], int cuantos) {
    int i, mejor = -1;
    const struct Lugar *l, *m;

    for (i = 0; i < cuantos; i++) {
        l = &partida.mundo.lugares[cercanos[i]];
        if (tarea_util_en(l) == NINGUNO) continue;
        if (mejor == -1) { mejor = i; continue; }
        m = &partida.mundo.lugares[cercanos[mejor]];
        if (l->bienestar < m->bienestar ||
            (l->bienestar == m->bienestar && dist[cercanos[i]] < dist[cercanos[mejor]]))
            mejor = i;
    }
    return mejor;
}

static void explicar_recomendacion(const int dist[], const int cercanos[], int r) {
    const struct Lugar *l;
    const struct Tarea *t;

    if (r == -1) {
        printf(GRIS "  Ningún lugar cercano tiene algo que la banda sepa resolver.\n" NORMAL);
        return;
    }
    l = &partida.mundo.lugares[cercanos[r]];
    t = &TAREAS[tarea_util_en(l)];
    printf(MAGENTA NEGRITA "  ! Recomendado: [%d] %s" NORMAL " (costo %d): ",
           r + 1, l->nombre, dist[cercanos[r]]);
    if (t->resuelve_proyecto != NINGUNO)
        printf("con \"%s\" pueden detener %s.\n", t->nombre,
               PROYECTOS[t->resuelve_proyecto].nombre);
    else
        printf("con \"%s\" pueden expulsar a %s.\n", t->nombre,
               ACTORES[t->expulsa_actor].nombre);
}

static int accion_moverse(const int dist[], const int anterior[]) {
    int cercanos[CERCANOS], cuantos, opcion, recomendado;

    cuantos = lugares_mas_cercanos(&partida.mundo, dist,
                                   partida.banda.ubicacion, cercanos, CERCANOS);
    printf("\n");
    consola_titulo("MAPA: LUGARES MÁS CERCANOS", ANCHO);
    recomendado = recomendar_lugar(dist, cercanos, cuantos);
    mapa_mostrar(&partida.mundo, partida.banda.ubicacion, dist, anterior,
                 cercanos, cuantos, recomendado);
    explicar_recomendacion(dist, cercanos, recomendado);
    opcion = leer_entero("¿A dónde van? (0 = cancelar): ", 0, cuantos);
    if (opcion == 0) return 0;
    viajar(anterior, cercanos[opcion - 1]);
    return 1;
}

static int accion_mision(const int dist[], const int anterior[]) {
    int opcion;
    const struct Mision *m;

    mostrar_misiones(dist);
    opcion = leer_entero("¿Ir a cuál misión? (0 = cancelar): ", 0, partida.num_misiones);
    if (opcion == 0) return 0;

    m = &partida.misiones[opcion - 1];
    if (m->completada) {
        printf("  Esa misión ya está completada.\n");
        return 0;
    }
    if (m->lugar == partida.banda.ubicacion) {
        printf("  Ya están ahí: hagan la tarea desde \"Hacer una tarea\".\n");
        return 0;
    }
    viajar(anterior, m->lugar);
    return 1;
}

static void aplicar_tarea(int tarea) {
    const struct Tarea *t = &TAREAS[tarea];
    struct Lugar *l = &partida.mundo.lugares[partida.banda.ubicacion];
    int efecto = 0, mision;

    printf("\nLa banda hace: " CIAN "%s" NORMAL "\n", t->nombre);

    if (t->resuelve_proyecto != NINGUNO &&
        lista_eliminar(&l->proyectos, t->resuelve_proyecto)) {
        printf(VERDE "  ✔ ¡Se detuvo el proyecto \"%s\"!" NORMAL "\n", PROYECTOS[t->resuelve_proyecto].nombre);
        efecto = 1;
    }
    if (t->expulsa_actor != NINGUNO &&
        lista_eliminar(&l->actores, t->expulsa_actor)) {
        printf(VERDE "  ✔ ¡%s se fue del lugar!" NORMAL "\n", ACTORES[t->expulsa_actor].nombre);
        efecto = 1;
    }

    if (t->tipo == RECUPERAR) {
        banda_recuperar(&partida.banda, t->salud_fisica, t->salud_mental);
        printf("  La banda recupera salud (física +%d, mental +%d).\n",
               t->salud_fisica, t->salud_mental);
    }

    // Sin efecto especial, la tarea igual ayuda un poco
    if (t->tipo == RESOLVER && !efecto && t->bienestar > 3) {
        printf("  No había nada que esta tarea resolviera aquí, pero ayuda un poco.\n");
        l->bienestar += 3;
    } else
        l->bienestar += t->bienestar;
    if (l->bienestar > 100) l->bienestar = 100;
    printf("  Bienestar de %s: ", l->nombre);
    consola_barra(l->bienestar, 100, 20);
    printf("  ");
    imprimir_estado(l->bienestar);
    printf("\n");

    mision = misiones_completar(&partida, tarea, partida.banda.ubicacion);
    if (mision != -1) {
        printf(VERDE NEGRITA "  ★ ¡MISIÓN COMPLETADA! La banda se siente orgullosa: +10 de salud ★" NORMAL "\n");
        banda_recuperar(&partida.banda, 10, 10);
    }
}

static int accion_tarea(void) {
    int tarea[MAX_BANDA * TAREAS_POR_PROFESION];
    int i, j, t, total = 0, opcion;
    const struct Persona *p;

    printf("\n");
    consola_titulo("TAREAS DISPONIBLES", ANCHO);
    for (i = 0; i < MAX_BANDA; i++) {
        p = &partida.banda.personas[i];
        if (!p->activa) continue;
        for (j = 0; lista_obtener(&p->tareas, j, &t); j++) {
            tarea[total] = t;
            total++;
            printf("  %2d. ", total);
            consola_columna(TAREAS[t].nombre, 30);
            printf("(%s)\n", p->nombre);
        }
    }
    opcion = leer_entero("¿Qué tarea hacen? (0 = cancelar): ", 0, total);
    if (opcion == 0) return 0;
    aplicar_tarea(tarea[opcion - 1]);
    return 1;
}

/* =====================================================
 * FIN DEL TURNO
 * ===================================================== */

static void tal_vez_llega_extra(void) {
    struct Persona nueva;

    if (partida.banda.turnos_extra > 0) return;      // ya hay alguien
    if (rand() % 100 >= PROB_EXTRA) return;

    banda_generar_extra(&partida.banda, &nueva);
    printf(AMARILLO "\nSe acerca %s (%s) y quiere unirse por %d turnos.\n" NORMAL,
           nueva.nombre, PROFESIONES[nueva.profesion].nombre, TURNOS_EXTRA);
    if (leer_si_no("¿La aceptan? (s/n): ")) {
        banda_agregar_extra(&partida.banda, &nueva, TURNOS_EXTRA);
        printf("  %s se une a la banda.\n", nueva.nombre);
    } else {
        lista_liberar(&nueva.tareas);
        printf("  %s sigue su camino.\n", nueva.nombre);
    }
}

static void fin_de_turno(void) {
    int i, se_fueron;

    for (i = 0; i < partida.mundo.n; i++)
        lugar_avanzar_turno(&partida.mundo.lugares[i]);

    se_fueron = banda_pasar_turno(&partida.banda);
    if (se_fueron > 0)
        printf(ROJO "\n%d persona(s) dejaron la banda.\n" NORMAL, se_fueron);

    partida.turno++;
    tal_vez_llega_extra();
}

/* =====================================================
 * CICLO DE TURNOS
 * ===================================================== */

static void jugar(void) {
    int dist[MAX_LUGARES], anterior[MAX_LUGARES];
    int opcion, uso_turno;

    while (banda_activos(&partida.banda) > 0) {
        dijkstra(&partida.mundo, partida.banda.ubicacion, dist, anterior);
        mostrar_lugar_actual();

        printf("\n");
        consola_linea(ANCHO);
        printf(" 1. Moverse     2. Hacer una tarea   3. Misiones\n");
        printf(" 4. Ver banda   5. Guardar           6. Volver al menú\n");
        consola_linea(ANCHO);
        opcion = leer_entero("> ", 1, 6);
        if (fin_entrada) return;

        uso_turno = 0;
        switch (opcion) {
            case 1: uso_turno = accion_moverse(dist, anterior); break;
            case 2: uso_turno = accion_tarea(); break;
            case 3: uso_turno = accion_mision(dist, anterior); break;
            case 4: mostrar_banda(); break;
            case 5:
                if (guardar_partida(&partida, ARCHIVO_PARTIDA))
                    printf("  Partida guardada en %s\n", ARCHIVO_PARTIDA);
                else
                    printf("  No se pudo guardar.\n");
                break;
            case 6: return;
        }
        if (uso_turno) fin_de_turno();
    }
    printf(ROJO NEGRITA "\nLa banda se disolvió después de %d turnos. Fin de la partida.\n" NORMAL,
           partida.turno);
}

/* =====================================================
 * MENÚ DE INICIO
 * ===================================================== */

static int nueva_partida(void) {
    int n, d, grupo[MAX_LUGARES], i, grupos, agregados;

    n = leer_entero("Cantidad de lugares (100-200): ", 100, 200);
    printf("Densidad de portales:\n");
    printf("  1. Muy escasa  2. Escasa  3. Normal  4. Densa  5. Muy densa\n");
    d = leer_entero("> ", 1, 5);

    if (hay_partida) partida_liberar(&partida);
    hay_partida = 0;

    grafo_inicializar(&partida.mundo, n);
    if (grafo_cargar_nombres(&partida.mundo, ARCHIVO_LUGARES) < n) {
        printf("No se encontraron suficientes nombres en %s\n", ARCHIVO_LUGARES);
        partida.mundo.n = 0;
        return 0;
    }
    grafo_generar_portales(&partida.mundo, (enum Densidad)(d - 1));

    grupos = kosaraju(&partida.mundo, grupo);
    agregados = reparar_conectividad(&partida.mundo);
    printf("\nMundo creado: %d lugares, %d portales.\n", n,
           grafo_contar_portales(&partida.mundo));
    printf("Componentes antes de reparar: %d. Portales agregados: %d. %s\n",
           grupos, agregados,
           es_fuertemente_conexo(&partida.mundo)
               ? VERDE "✔ Mundo conectado." NORMAL : ROJO "ERROR" NORMAL);

    for (i = 0; i < n; i++)
        lugar_poblar(&partida.mundo.lugares[i]);

    banda_crear(&partida.banda, rand() % n);
    misiones_generar(&partida);
    partida.turno = 1;
    hay_partida = 1;

    mostrar_banda();
    return 1;
}

void juego_ejecutar(void) {
    int opcion;

    consola_titulo("UN CALABOZO - versión apoyo mutuo", ANCHO);

    while (1) {
        printf("\n 1. Nueva partida\n 2. Cargar partida\n");
        if (hay_partida) printf(" 3. Continuar partida\n");
        printf(" 0. Salir\n");
        opcion = leer_entero("> ", 0, hay_partida ? 3 : 2);

        if (opcion == 0 || fin_entrada) break;
        if (opcion == 1 && nueva_partida()) jugar();
        if (opcion == 2) {
            if (hay_partida) partida_liberar(&partida);
            hay_partida = cargar_partida(&partida, ARCHIVO_PARTIDA);
            if (hay_partida) {
                printf("Partida cargada (turno %d).\n", partida.turno);
                jugar();
            } else {
                printf("No se pudo cargar %s\n", ARCHIVO_PARTIDA);
            }
        }
        if (opcion == 3) jugar();
    }

    if (hay_partida) partida_liberar(&partida);
    printf("¡Hasta la próxima!\n");
}
