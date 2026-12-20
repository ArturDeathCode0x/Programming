#include <stdio.h>
#include "cores.h"

void corIniciar(const char *cor) {
    if (cor != NULL) {
        printf("%s", cor);
    }
}

void corFinalizar(void) {
    printf("%s", RESET);
}

void imprimirCor(const char *cor, const char *texto) {
    corIniciar(cor);
    printf("%s", texto);
    corFinalizar();
}
