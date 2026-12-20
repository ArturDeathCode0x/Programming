#include <stdio.h>
#include <math.h>
#include "dificuldade.h"
#include "entrada.h"
#include "cores/cores.h"

#define TOTAL_NIVEIS 3

/* Tabelas paralelas: indice 0 = facil, 1 = medio, 2 = dificil. */
static const char *NOMES[TOTAL_NIVEIS] = { "Facil", "Medio", "Dificil" };
static const int MAXIMOS[TOTAL_NIVEIS] = { 100, 1000, 10000 };

/* Busca binaria resolve qualquer numero em ceil(log2(maximo)) tentativas. */
int calcularTentativas(int maximo) {
    return (int)ceil(log2((double)maximo));
}

static void mostrarNiveis(void) {
    int i;
    const char *cores[TOTAL_NIVEIS] = { VERDE_C, AMARELO_C, VERMELHO_C };

    printf("\n");
    corIniciar(CIANO NEGRITO);
    printf("  +------------ NIVEL DE SEGURANCA ------------+\n");
    corFinalizar();
    for (i = 0; i < TOTAL_NIVEIS; i++) {
        corIniciar(cores[i]);
        printf("  |  [%d] %-7s  faixa: 1-%-6d  tentativas: %-2d |\n",
               i + 1, NOMES[i], MAXIMOS[i], calcularTentativas(MAXIMOS[i]));
        corFinalizar();
    }
    corIniciar(CIANO NEGRITO);
    printf("  +--------------------------------------------+\n");
    corFinalizar();
}

/* Devolve 1 se escolheu, 0 se a entrada acabou (EOF). */
int escolherDificuldade(Dificuldade *d) {
    int opcao = 0;
    StatusEntrada st;

    mostrarNiveis();
    do {
        imprimirCor(BRANCO, "  Escolha o nivel > ");
        fflush(stdout);
        st = lerInteiro(1, TOTAL_NIVEIS, &opcao);
        if (st == ENTRADA_INVALIDA) {
            imprimirCor(VERMELHO, "  [!] Opcao invalida! Digite 1, 2 ou 3.\n");
        }
    } while (st == ENTRADA_INVALIDA);

    if (st != ENTRADA_OK) {
        return 0;
    }
    d->nome = NOMES[opcao - 1];
    d->maximo = MAXIMOS[opcao - 1];
    d->tentativas = calcularTentativas(d->maximo);
    return 1;
}
