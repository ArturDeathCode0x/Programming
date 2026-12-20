#include <stdio.h>
#include <string.h>
#include "ranking.h"
#include "cores/cores.h"

void rankingIniciar(Ranking *r) {
    r->total = 0;
}

/* Insercao ordenada: acha a posicao, empurra os piores para baixo e descarta
   o ultimo se estiver cheio. Em empate, quem chegou primeiro fica na frente.
   Devolve a posicao (1..10) ou 0 se nao entrou no top 10. */
int rankingInserir(Ranking *r, const char *nome, int tentativas) {
    int pos = r->total;
    int i;

    for (i = 0; i < r->total; i++) {
        if (tentativas < r->lista[i].tentativas) {
            pos = i;
            break;
        }
    }
    if (pos >= RANKING_MAX) {
        return 0;
    }
    if (r->total < RANKING_MAX) {
        r->total++;
    }
    for (i = r->total - 1; i > pos; i--) {
        r->lista[i] = r->lista[i - 1];
    }
    strncpy(r->lista[pos].nome, nome, NOME_MAX - 1);
    r->lista[pos].nome[NOME_MAX - 1] = '\0';
    r->lista[pos].tentativas = tentativas;
    return pos + 1;
}

/* Formato do arquivo: uma linha por jogador -> "<tentativas> <nome>". */
int rankingCarregar(Ranking *r, const char *arquivo) {
    FILE *f = fopen(arquivo, "r");
    char nome[NOME_MAX];
    int tentativas;

    if (f == NULL) {
        return 0;
    }
    /* %49 = NOME_MAX - 1 */
    while (fscanf(f, "%d %49[^\n]", &tentativas, nome) == 2) {
        if (tentativas > 0) {
            rankingInserir(r, nome, tentativas);
        }
    }
    fclose(f);
    return 1;
}

int rankingSalvar(const Ranking *r, const char *arquivo) {
    FILE *f = fopen(arquivo, "w");
    int i;

    if (f == NULL) {
        return 0;
    }
    for (i = 0; i < r->total; i++) {
        fprintf(f, "%d %s\n", r->lista[i].tentativas, r->lista[i].nome);
    }
    fclose(f);
    return 1;
}

void rankingExibir(const Ranking *r) {
    static const char *CORES[] = { AMARELO_C NEGRITO, BRANCO NEGRITO, MAGENTA_C };
    int i;

    printf("\n");
    corIniciar(CIANO NEGRITO);
    printf("  +================ HALL DOS HACKERS ================+\n");
    printf("  |  #   %-28s  %-10s |\n", "NOME", "TENTATIVAS");
    printf("  +--------------------------------------------------+\n");
    corFinalizar();

    if (r->total == 0) {
        corIniciar(VERMELHO);
        printf("  |  Nenhum hacker no ranking ainda.                 |\n");
        corFinalizar();
        corIniciar(CIANO NEGRITO);
        printf("  +--------------------------------------------------+\n");
        corFinalizar();
        return;
    }

    for (i = 0; i < r->total; i++) {
        const char *cor = i < 3 ? CORES[i] : CIANO;
        corIniciar(cor);
        printf("  | %2d.  %-28.28s  %5d      |\n", i + 1, r->lista[i].nome,
               r->lista[i].tentativas);
        corFinalizar();
    }
    corIniciar(CIANO NEGRITO);
    printf("  +--------------------------------------------------+\n");
    corFinalizar();
}
