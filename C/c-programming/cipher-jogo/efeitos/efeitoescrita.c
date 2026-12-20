#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <time.h>
#include "efeitoescrita.h"

/* Imprime o texto caractere a caractere com pequeno atraso. */
void escreverLento(const char *texto) {
    struct timespec t;
    int i = 0;

    t.tv_sec = 0;
    t.tv_nsec = 20000000L; /* 20ms por caractere */

    if (texto == NULL) {
        return;
    }
    while (texto[i] != '\0') {
        putchar(texto[i]);
        fflush(stdout);
        if (texto[i] != '\n') {
            nanosleep(&t, NULL);
        }
        i++;
    }
}
