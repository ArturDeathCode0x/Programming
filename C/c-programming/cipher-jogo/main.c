#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ascii/titulo.h"
#include "jogo/menu.h"
#include "jogo/ranking.h"

int main(void) {
    Ranking ranking;
    int opcao;

    srand((unsigned)time(NULL));
    rankingIniciar(&ranking);
    rankingCarregar(&ranking, ARQUIVO_RANKING);

    printf("\033[2J\033[H");
    mostrarTitulo();
    if (!telaStart()) {
        return 0;
    }
    printf("\033[2J\033[H");
    mostrarTitulo();
    do {
        opcao = menuPrincipal();
        executarOpcao(opcao, &ranking);
        if (opcao != 0) {
            mostrarTitulo();
        }
    } while (opcao != 0);

    return 0;
}
