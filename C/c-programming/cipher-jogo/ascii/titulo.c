#include <stdio.h>
#include "titulo.h"
#include "cores/cores.h"

void mostrarTitulo(void) {
    printf("\n");
    corIniciar(CIANO NEGRITO);
    printf("  +========================================================+\n");
    printf("  |                                                        |\n");
    corFinalizar();
    corIniciar(CIANO_C NEGRITO);
    printf("  |   ██████╗ ██╗██████╗ ██╗  ██╗███████╗██████╗           |\n");
    printf("  |  ██╔════╝ ██║██╔══██╗██║  ██║██╔════╝██╔══██╗          |\n");
    printf("  |  ██║      ██║██████╔╝███████║█████╗  ██████╔╝          |\n");
    printf("  |  ██║      ██║██╔═══╝ ██╔══██║██╔══╝  ██╔══██╗          |\n");
    printf("  |  ╚██████╗ ██║██║     ██║  ██║███████╗██║  ██║          |\n");
    printf("  |   ╚═════╝ ╚═╝╚═╝     ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝          |\n");
    corFinalizar();
    corIniciar(CIANO NEGRITO);
    printf("  |                                                        |\n");
    corFinalizar();
    corIniciar(VERMELHO_C NEGRITO);
    printf("  |          >>> ADIVINHE O NUMERO DO VILAO <<<            |\n");
    corFinalizar();
    corIniciar(AMARELO_C);
    printf("  |        Hackeie o terminal. Quebre a cifra.             |\n");
    corFinalizar();
    corIniciar(CIANO NEGRITO);
    printf("  |                                                        |\n");
    printf("  +========================================================+\n");
    corFinalizar();
    printf("\n");
}
