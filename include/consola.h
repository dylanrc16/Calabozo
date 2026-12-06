/*
 * consola.h
 * Interfaz de consola: colores (códigos ANSI), barras de
 * salud/bienestar y títulos con bordes. Sin bibliotecas extra.
 * En Linux funciona directo; en Windows se activa con
 * consola_activar().
 */

#ifndef CONSOLA_H
#define CONSOLA_H

#define ROJO     "\033[31m"
#define VERDE    "\033[32m"
#define AMARILLO "\033[33m"
#define AZUL     "\033[34m"
#define MAGENTA  "\033[35m"
#define CIAN     "\033[36m"
#define GRIS     "\033[90m"
#define NEGRITA  "\033[1m"
#define NORMAL   "\033[0m"

void consola_activar(void);
const char *consola_color_nivel(int valor);   // rojo, amarillo o verde
const char *consola_color_estado(int bienestar); // color de Crítico/Malo/Estable/Bueno
void consola_barra(int valor, int maximo, int ancho);
void consola_titulo(const char *texto, int ancho);
void consola_linea(int ancho);
void consola_columna(const char *texto, int ancho);

#endif
