#include <stdio.h>
#include <string.h>
#include "consola.h"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// En Windows hay que pedirle a la consola que entienda los
// códigos ANSI y que use UTF-8. En Linux no hace falta nada.
void consola_activar(void) {
#ifdef _WIN32
    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (GetConsoleMode(salida, &modo))
        SetConsoleMode(salida, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Verde si está bien, amarillo si está a medias, rojo si está mal
const char *consola_color_nivel(int valor) {
    if (valor >= 60) return VERDE;
    if (valor >= 30) return AMARILLO;
    return ROJO;
}

// Un color por estado del lugar (mismos rangos que lugar_estado)
const char *consola_color_estado(int bienestar) {
    if (bienestar < 25) return ROJO;       // Crítico
    if (bienestar < 50) return AMARILLO;   // Malo
    if (bienestar < 75) return CIAN;       // Estable
    return VERDE;                          // Bueno
}

// Ej: consola_barra(70, 100, 10) -> ███████░░░  70
void consola_barra(int valor, int maximo, int ancho) {
    int llenos = (maximo > 0) ? valor * ancho / maximo : 0;
    int i;

    printf("%s", consola_color_nivel(valor * 100 / (maximo > 0 ? maximo : 1)));
    for (i = 0; i < ancho; i++)
        printf("%s", i < llenos ? "█" : "░");
    printf(NORMAL " %3d", valor);
}

// Cantidad de letras (no de bytes) de un texto UTF-8
static int letras(const char *texto) {
    int total = 0;
    const unsigned char *c;
    for (c = (const unsigned char *)texto; *c; c++)
        if ((*c & 0xC0) != 0x80) total++;   // no es byte de continuación
    return total;
}

void consola_linea(int ancho) {
    int i;
    printf(GRIS);
    for (i = 0; i < ancho; i++) printf("─");
    printf(NORMAL "\n");
}

//  ┌────────────┐
//  │   TEXTO    │
//  └────────────┘
void consola_titulo(const char *texto, int ancho) {
    int i, espacio = ancho - 2 - letras(texto);
    int izq = espacio / 2, der = espacio - izq;

    printf(CIAN "┌");
    for (i = 0; i < ancho - 2; i++) printf("─");
    printf("┐\n│" NORMAL NEGRITA);
    for (i = 0; i < izq; i++) printf(" ");
    printf("%s", texto);
    for (i = 0; i < der; i++) printf(" ");
    printf(NORMAL CIAN "│\n└");
    for (i = 0; i < ancho - 2; i++) printf("─");
    printf("┘" NORMAL "\n");
}

// Imprime texto y rellena con espacios hasta "ancho" letras
void consola_columna(const char *texto, int ancho) {
    int n = letras(texto);
    printf("%s", texto);
    while (n++ < ancho) printf(" ");
}
