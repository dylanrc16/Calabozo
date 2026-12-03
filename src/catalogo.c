#include "catalogo.h"

/* ---------- Proyectos dañinos (bajan el bienestar del lugar) ---------- */
const struct Proyecto PROYECTOS[NUM_PROYECTOS] = {
    /* 0 */ {"Mina a cielo abierto",   2},
    /* 1 */ {"Monocultivo de piña",    1},
    /* 2 */ {"Contaminación del río",  2},
    /* 3 */ {"Relleno sanitario",      1},
    /* 4 */ {"Tala ilegal",            2},
    /* 5 */ {"Represa hidroeléctrica", 1}
};

/* ---------- Actores (atacan a la banda) ---------- */
const struct Actor ACTORES[NUM_ACTORES] = {
    /*      nombre                        físico mental */
    /* 0 */ {"Empresa minera",              8,     4},
    /* 1 */ {"Gobierno local corrupto",     3,     8},
    /* 2 */ {"Seguridad privada",          10,     3},
    /* 3 */ {"Agroexportadora",             5,     5},
    /* 4 */ {"Especuladores inmobiliarios", 2,     7},
    /* 5 */ {"Medios de desinformación",    0,    10}
};

/* ---------- Tareas ---------- */
const struct Tarea TAREAS[NUM_TAREAS] = {
    /*       nombre                          tipo       proyecto actor    bien fis men */
    /*  0 */ {"Parque eólico",               RESOLVER,  5,       NINGUNO, 15,  0,  0},
    /*  1 */ {"Paneles solares comunitarios",RESOLVER,  NINGUNO, NINGUNO, 10,  0,  0},
    /*  2 */ {"Restaurar zona minera",       RESOLVER,  0,       NINGUNO, 20,  0,  0},
    /*  3 */ {"Agroecología",                RESOLVER,  1,       NINGUNO, 20,  0,  0},
    /*  4 */ {"Limpiar el río",              RESOLVER,  2,       NINGUNO, 15,  0,  0},
    /*  5 */ {"Compostaje comunitario",      RESOLVER,  3,       NINGUNO, 15,  0,  0},
    /*  6 */ {"Reforestar",                  RESOLVER,  4,       NINGUNO, 20,  0,  0},
    /*  7 */ {"Demanda legal",               RESOLVER,  NINGUNO, 0,        5,  0,  0},
    /*  8 */ {"Asamblea vecinal",            RESOLVER,  NINGUNO, 1,        5,  0,  0},
    /*  9 */ {"Defensa comunitaria",         RESOLVER,  NINGUNO, 2,        5,  0,  0},
    /* 10 */ {"Cooperativa de comercio justo",RESOLVER, NINGUNO, 3,        5,  0,  0},
    /* 11 */ {"Vivienda digna",              RESOLVER,  NINGUNO, 4,        5,  0,  0},
    /* 12 */ {"Radio comunitaria",           RESOLVER,  NINGUNO, 5,        5,  0,  0},
    /* 13 */ {"Descansar",                   RECUPERAR, NINGUNO, NINGUNO,  0, 15,  5},
    /* 14 */ {"Círculo de apoyo",            RECUPERAR, NINGUNO, NINGUNO,  0,  5, 15},
    /* 15 */ {"Cocina colectiva",            RECUPERAR, NINGUNO, NINGUNO,  5, 10, 10}
};

/* ---------- Profesiones ---------- */
const struct Profesion PROFESIONES[NUM_PROFESIONES] = {
    /*      nombre                     fis men   tareas */
    /* 0 */ {"Ingeniería eléctrica",     70, 60, { 0,  1, 13}},
    /* 1 */ {"Biología",                 60, 70, { 4,  6, 14}},
    /* 2 */ {"Agronomía",                75, 60, { 3,  5, 15}},
    /* 3 */ {"Ingeniería ambiental",     65, 65, { 2,  4, 13}},
    /* 4 */ {"Derecho",                  55, 70, { 7, 11, 14}},
    /* 5 */ {"Psicología",               50, 90, {14,  8, 15}},
    /* 6 */ {"Periodismo",               55, 65, {12,  7, 13}},
    /* 7 */ {"Organización comunitaria", 60, 75, { 8, 10, 15}},
    /* 8 */ {"Medicina",                 60, 80, {13, 14, 15}},
    /* 9 */ {"Ingeniería forestal",      80, 55, { 6,  9, 13}}
};

/* ---------- Nombres para las personas ---------- */
const char *const NOMBRES_PERSONAS[NUM_NOMBRES] = {
    "Ana", "Luis", "Mariela", "Esteban", "Sofía",
    "Andrés", "Valeria", "Diego", "Camila", "Josué",
    "Daniela", "Kevin", "Fernanda", "Marco", "Paola",
    "Jimena", "Gabriel", "Natalia", "Sebastián", "Laura"
};
