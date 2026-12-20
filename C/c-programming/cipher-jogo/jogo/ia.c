#include <stdio.h>
#include <string.h>
#include "ia.h"
#include "dificuldade.h"
#include "entrada.h"
#include "ui.h"
#include "cores/cores.h"

static void introducao(const Dificuldade *d) {
    printf("\n");
    corIniciar(MAGENTA_C NEGRITO);
    printf("  +================================================+\n");
    printf("  |       MODO 2 - CIPHER ADIVINHA O SEU NUMERO   |\n");
    printf("  +================================================+\n");
    corFinalizar();
    uiFalar(VERMELHO, "  Cipher: Pense num numero... eu vou quebrar sua cifra.\n");
    corIniciar(CIANO);
    printf("  Nivel: %-8s | Faixa: 1-%-6d\n", d->nome, d->maximo);
    printf("\n");
    printf("  Responda a cada chute do computador:\n");
    corFinalizar();
    corIniciar(AMARELO_C);
    printf("    [>]  Meu numero e MAIOR\n");
    printf("    [<]  Meu numero e MENOR\n");
    printf("    [=]  Acertou!\n");
    corFinalizar();
    uiSeparador();
    printf("\n");
}

/* Le '>', '<' ou '='. Devolve 0 apenas se a entrada acabou. */
static int lerResposta(char *resposta) {
    char linha[16];

    for (;;) {
        imprimirCor(BRANCO, "  Sua resposta [> < =]: ");
        fflush(stdout);
        if (lerLinha(linha, sizeof linha) != ENTRADA_OK) {
            return 0;
        }
        aparar(linha);
        if (strlen(linha) == 1 && strchr("<>=", linha[0]) != NULL) {
            *resposta = linha[0];
            return 1;
        }
        imprimirCor(VERMELHO, "  [!] Resposta invalida! Use >, < ou =.\n");
    }
}

static void perguntar(int chutes, int chute) {
    uiBarra(MAGENTA_C, "CALCULANDO", 350);
    corIniciar(AMARELO_C NEGRITO);
    printf("\n  Chute #%d: seu numero e %d?\n", chutes, chute);
    corFinalizar();
}

static void mostrarResultado(int chutes, int limite) {
    printf("\n");
    uiBarra(VERDE_C, "QUEBRANDO CIFRA", 700);
    corIniciar(VERDE_C NEGRITO);
    printf("\n  +================================================+\n");
    printf("  |          CIPHER QUEBROU A SUA CIFRA!          |\n");
    printf("  +================================================+\n");
    corFinalizar();
    corIniciar(CIANO);
    printf("  O computador acertou em %d chute(s).\n", chutes);
    printf("  Maximo teorico da busca binaria: %d chute(s).\n", limite);
    corFinalizar();
}

/* Busca binaria: [inicio, fim] guarda o intervalo ainda possivel; a cada
   chute no meio, metade dos candidatos e descartada -> O(log n). */
int jogarIA(void) {
    Dificuldade dif;
    int inicio = 1;
    int fim;
    int meio;
    int chutes = 0;
    char resposta = '\0';

    if (!escolherDificuldade(&dif)) {
        return 0;
    }
    fim = dif.maximo;
    introducao(&dif);
    do {
        if (inicio > fim) {
            corIniciar(VERMELHO NEGRITO);
            printf("\n  +================================================+\n");
            printf("  |   CONTRADICAO DETECTADA NAS SUAS RESPOSTAS!   |\n");
            printf("  +================================================+\n");
            corFinalizar();
            uiFalar(VERMELHO, "  Cipher: Voce mentiu! Suas respostas se contradizem.\n");
            return 1;
        }
        meio = inicio + (fim - inicio) / 2;
        chutes++;
        perguntar(chutes, meio);
        if (!lerResposta(&resposta)) {
            return 0;
        }
        if (resposta == '>') {
            inicio = meio + 1;
        } else if (resposta == '<') {
            fim = meio - 1;
        }
    } while (resposta != '=');

    mostrarResultado(chutes, dif.tentativas);
    return 1;
}
