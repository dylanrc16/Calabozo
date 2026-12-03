#include <stdlib.h>   // malloc, free
#include "lista.h"

void lista_inicializar(struct Lista *l) {
    l->inicio = NULL;
    l->cantidad = 0;
}

// Agrega al final de la lista
int lista_agregar(struct Lista *l, int dato) {
    struct Nodo *nuevo = malloc(sizeof(struct Nodo));
    struct Nodo *actual;

    if (nuevo == NULL) return 0;       // no hubo memoria
    nuevo->dato = dato;
    nuevo->siguiente = NULL;

    if (l->inicio == NULL) {
        l->inicio = nuevo;
    } else {
        actual = l->inicio;
        while (actual->siguiente != NULL)
            actual = actual->siguiente;
        actual->siguiente = nuevo;
    }
    l->cantidad++;
    return 1;
}

int lista_contiene(const struct Lista *l, int dato) {
    struct Nodo *actual = l->inicio;
    while (actual != NULL) {
        if (actual->dato == dato) return 1;
        actual = actual->siguiente;
    }
    return 0;
}

// Elimina la primera vez que aparece "dato"
int lista_eliminar(struct Lista *l, int dato) {
    struct Nodo *actual = l->inicio;
    struct Nodo *anterior = NULL;

    while (actual != NULL && actual->dato != dato) {
        anterior = actual;
        actual = actual->siguiente;
    }
    if (actual == NULL) return 0;      // no estaba

    if (anterior == NULL)
        l->inicio = actual->siguiente; // era el primero
    else
        anterior->siguiente = actual->siguiente;

    free(actual);
    l->cantidad--;
    return 1;
}

// Devuelve el dato en la posición dada (0 = el primero)
int lista_obtener(const struct Lista *l, int posicion, int *dato) {
    struct Nodo *actual = l->inicio;
    int i = 0;

    if (posicion < 0) return 0;
    while (actual != NULL && i < posicion) {
        actual = actual->siguiente;
        i++;
    }
    if (actual == NULL) return 0;
    *dato = actual->dato;
    return 1;
}

void lista_liberar(struct Lista *l) {
    struct Nodo *actual = l->inicio;
    struct Nodo *siguiente;

    while (actual != NULL) {
        siguiente = actual->siguiente;   // guardar antes de liberar
        free(actual);
        actual = siguiente;
    }
    l->inicio = NULL;
    l->cantidad = 0;
}
