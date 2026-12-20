#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "humano.h"
#include "dificuldade.h"
#include "entrada.h"
#include "ui.h"
#include "cores/cores.h"

static const char *PROVOCACOES[] = {
    "  Cipher: Errou feio, hacker...\n",
    "  Cipher: Meu firewall agradece.\n",
    "  Cipher: Tique-taque... o tempo esta acabando.\n",
    "  Cipher: Assim voce nao passa do nivel basico.\n"
};
#define TOTAL_PROVOCACOES ((int)(sizeof PROVOCACOES / sizeof PROVOCACOES[0]))

static void introducao(const Dificuldade *d) {
    printf("\n");
    corIniciar(VERMELHO_C NEGRITO);
    printf("  +================================================+\n");
    printf("  |          MODO 1 - VOCE ADIVINHA O CODIGO       |\n");
    printf("  +================================================+\n");
    corFinalizar();
    uiFalar(VERMELHO, "  Cipher: Voce esta preso no meu terminal...\n");
    corIniciar(CIANO);
    printf("  Nivel: %-8s | Faixa: 1-%-6d | Tentativas: %d\n",
           d->nome, d->maximo, d->tentativas);
    corFinalizar();
    uiSeparador();
    uiBarra(CIANO, "CONECTANDO", 900);
    printf("\n");
}

/* Le um palpite valido em [1, maximo]; repete se for invalido.
   Devolve 0 apenas se a entrada acabou. */
static int lerPalpite(int maximo, int *palpite) {
    StatusEntrada st;

    do {
        corIniciar(VERDE_C NEGRITO);
        printf("  Palpite (1-%d) > ", maximo);
        corFinalizar();
        fflush(stdout);
        st = lerInteiro(1, maximo, palpite);
        if (st == ENTRADA_INVALIDA) {
            imprimirCor(VERMELHO, "  [!] Entrada invalida! Digite um numero dentro do intervalo.\n");
        }
    } while (st == ENTRADA_INVALIDA);
    return st == ENTRADA_OK;
}

static void darDica(int palpite, int segredo) {
    if (palpite == segredo) {
        return;
    }
    if (palpite < segredo) {
        uiFalar(AMARELO_C, "  >> Dica: o codigo e MAIOR.\n");
    } else {
        uiFalar(AMARELO_C, "  >> Dica: o codigo e MENOR.\n");
    }
    if (rand() % 2 == 0) {
        uiFalar(VERMELHO, PROVOCACOES[rand() % TOTAL_PROVOCACOES]);
    }
}

/* Historico: todos os palpites, coloridos por quente/frio. */
static void mostrarHistorico(const int *historico, int n, int segredo, int maximo) {
    const char *rotulo;
    const char *cor;
    int i;

    corIniciar(BRANCO);
    printf("  Historico: ");
    corFinalizar();
    for (i = 0; i < n; i++) {
        if (historico[i] == segredo) {
            corIniciar(VERDE_C NEGRITO);
            printf("[%d ACERTOU] ", historico[i]);
        } else {
            cor = uiTemperatura(abs(historico[i] - segredo), maximo, &rotulo);
            corIniciar(cor);
            printf("[%d %s,%s] ", historico[i], rotulo,
                   historico[i] < segredo ? "maior" : "menor");
        }
        corFinalizar();
    }
    putchar('\n');
}

static void registrarVitoria(Ranking *r, int tentativas) {
    char nome[NOME_MAX];
    int pos;

    printf("\n");
    uiBarra(VERDE_C, "DESCRIPTOGRAFANDO", 900);
    corIniciar(VERDE_C NEGRITO);
    printf("\n  +================================================+\n");
    printf("  |       ACESSO CONCEDIDO! VOCE ESCAPOU!         |\n");
    printf("  +================================================+\n");
    corFinalizar();
    corIniciar(CIANO);
    printf("  Codigo quebrado em %d tentativa(s).\n", tentativas);
    corFinalizar();

    imprimirCor(AMARELO_C, "  Digite seu nome para o ranking: ");
    fflush(stdout);
    if (lerLinha(nome, sizeof nome) != ENTRADA_OK) {
        return;
    }
    aparar(nome);
    if (nome[0] == '\0') {
        strcpy(nome, "Anonimo");
    }
    pos = rankingInserir(r, nome, tentativas);
    if (pos == 0) {
        imprimirCor(AMARELO, "  Nao foi dessa vez: fora do top 10.\n");
        return;
    }
    corIniciar(VERDE_C NEGRITO);
    printf("  Voce entrou no ranking na posicao %d!\n", pos);
    corFinalizar();
    if (!rankingSalvar(r, ARQUIVO_RANKING)) {
        imprimirCor(VERMELHO, "  [!] Aviso: nao foi possivel salvar o ranking.\n");
    }
}

static void finalizarPartida(Ranking *r, int venceu, int segredo, int tentativas) {
    if (venceu) {
        registrarVitoria(r, tentativas);
        return;
    }
    printf("\n");
    uiBarra(VERMELHO, "SISTEMA TRAVADO", 800);
    corIniciar(VERMELHO NEGRITO);
    printf("\n  +================================================+\n");
    printf("  |         FALHA! O CIPHER VENCEU!               |\n");
    printf("  +================================================+\n");
    corFinalizar();
    corIniciar(VERMELHO_C);
    printf("  Tentativas esgotadas! O codigo era: %d\n", segredo);
    corFinalizar();
}

int jogarHumano(Ranking *ranking) {
    Dificuldade dif;
    int *historico;
    int segredo;
    int palpite = 0;
    int tentativas = 0;
    int ok = 1;

    if (!escolherDificuldade(&dif)) {
        return 0;
    }
    /* vetor dinamico com 1 posicao por tentativa permitida (liberado no fim) */
    historico = malloc((size_t)dif.tentativas * sizeof *historico);
    if (historico == NULL) {
        imprimirCor(VERMELHO, "Sem memoria!\n");
        return 0;
    }
    segredo = 1 + rand() % dif.maximo;
    introducao(&dif);
    do {
        corIniciar(CIANO NEGRITO);
        printf("  -------- Tentativa %d/%d --------\n", tentativas + 1, dif.tentativas);
        corFinalizar();
        if (!lerPalpite(dif.maximo, &palpite)) {
            ok = 0;
            break;
        }
        historico[tentativas++] = palpite;
        darDica(palpite, segredo);
        mostrarHistorico(historico, tentativas, segredo, dif.maximo);
        printf("\n");
    } while (palpite != segredo && tentativas < dif.tentativas);

    if (ok) {
        finalizarPartida(ranking, palpite == segredo, segredo, tentativas);
    }
    free(historico);
    return ok;
}
