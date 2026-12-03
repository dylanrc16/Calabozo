/*
 * lista.h
 * Lista enlazada simple de enteros.
 * Guarda números de catálogo (ids): las tareas que puede
 * hacer cada persona y los actores/proyectos de cada lugar.
 */

#ifndef LISTA_H
#define LISTA_H

struct Nodo {
    int dato;
    struct Nodo *siguiente;
};

struct Lista {
    struct Nodo *inicio;
    int cantidad;
};

void lista_inicializar(struct Lista *l);
int  lista_agregar(struct Lista *l, int dato);
int  lista_contiene(const struct Lista *l, int dato);
int  lista_eliminar(struct Lista *l, int dato);
int  lista_obtener(const struct Lista *l, int posicion, int *dato);
void lista_liberar(struct Lista *l);

#endif
