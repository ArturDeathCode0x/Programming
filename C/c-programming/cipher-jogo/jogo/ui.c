#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "ui.h"
#include "entrada.h"
#include "efeitos/efeitoescrita.h"
#include "cores/cores.h"

/* Pausa em milissegundos (nanosleep esta em time.h). */
void uiPausa(long ms) {
    struct timespec t;

    if (ms < 0) {
        ms = 0;
    }
    t.tv_sec = ms / 1000;
    t.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
}

/* Limpa a tela e posiciona o cursor no topo. */
void uiLimparTela(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* Linha separadora decorativa. */
void uiSeparador(void) {
    corIniciar(CIANO);
    printf("============================================================\n");
    corFinalizar();
}

/* Cabecalho destacado com bordas. */
void uiCabecalho(const char *cor, const char *titulo) {
    size_t len = strlen(titulo);
    size_t largura = len + 6;
    size_t i;

    if (largura < 40) {
        largura = 40;
    }
    corIniciar(cor);
    printf("+");
    for (i = 0; i < largura; i++) putchar('-');
    printf("+\n|   %s", titulo);
    for (i = strlen(titulo) + 4; i < largura; i++) putchar(' ');
    printf("|\n+");
    for (i = 0; i < largura; i++) putchar('-');
    printf("+\n");
    corFinalizar();
}

/* Pausa ate o usuario pressionar ENTER. */
void uiPressioneEnter(void) {
    char linha[8];

    corIniciar(BRANCO);
    printf("\nPressione ENTER para continuar...");
    corFinalizar();
    fflush(stdout);
    (void)lerLinha(linha, sizeof linha);
}

/* Texto com efeito de digitacao (escreverLento) e cor. */
void uiFalar(const char *cor, const char *texto) {
    corIniciar(cor);
    escreverLento(texto);
    corFinalizar();
}

/* Barra de progresso animada, estilo "hackeando o terminal". */
void uiBarra(const char *cor, const char *rotulo, int duracaoMs) {
    const int largura = 24;
    int i;
    int j;

    for (i = 0; i <= largura; i++) {
        corIniciar(cor);
        printf("\r  %-18s [", rotulo);
        for (j = 0; j < largura; j++) {
            putchar(j < i ? '#' : '.');
        }
        printf("] %3d%%", i * 100 / largura);
        corFinalizar();
        fflush(stdout);
        uiPausa(duracaoMs / largura);
    }
    putchar('\n');
}

/* Quente/frio: cor e rotulo conforme a distancia relativa ao maximo. */
const char *uiTemperatura(int distancia, int maximo, const char **rotulo) {
    int pct = distancia * 100 / maximo;

    if (pct <= 2) {
        *rotulo = "QUENTISSIMO";
        return VERMELHO_C NEGRITO;
    }
    if (pct <= 10) {
        *rotulo = "quente";
        return VERMELHO_C;
    }
    if (pct <= 25) {
        *rotulo = "morno";
        return AMARELO_C;
    }
    if (pct <= 50) {
        *rotulo = "frio";
        return CIANO;
    }
    *rotulo = "gelado";
    return AZUL_C;
}
