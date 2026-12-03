#include <stdlib.h>   // srand
#include <time.h>     // time
#include "juego.h"
#include "consola.h"

int main(void) {
    consola_activar();   // colores y UTF-8 en Windows
    srand(time(NULL));
    juego_ejecutar();
    return 0;
}
