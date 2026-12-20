#include <stdio.h>
#include "menu.h"
#include "entrada.h"
#include "humano.h"
#include "ia.h"
#include "ui.h"
#include "cores/cores.h"

/* Tela inicial: "start" comeca; qualquer outra coisa sai. Devolve 1 ou 0. */
int telaStart(void) {
    char comando[20];

    corIniciar(CIANO);
    printf("  +-----------------------------------------------+\n");
    printf("  |  [start] Iniciar jogo   [qualquer] Sair       |\n");
    printf("  +-----------------------------------------------+\n");
    corFinalizar();
    imprimirCor(BRANCO, "  > ");
    fflush(stdout);
    if (lerLinha(comando, sizeof comando) != ENTRADA_OK) {
        return 0;
    }
    aparar(comando);
    if (!igualIgnorandoCaso(comando, "start")) {
        uiFalar(VERMELHO, "\n  [!] Acesso negado. Encerrando...\n");
        return 0;
    }
    printf("\n");
    uiFalar(VERDE_C, "  [+] TERMINAL CIPHER INICIADO...\n");
    uiBarra(CIANO, "CARREGANDO", 900);
    return 1;
}

/* Mostra o menu e le a opcao (0 a 3). Em EOF devolve 0 (sair). */
int menuPrincipal(void) {
    int opcao = 0;
    StatusEntrada st;

    printf("\n");
    corIniciar(CIANO NEGRITO);
    printf("  +================ MENU PRINCIPAL ================+\n");
    corFinalizar();
    corIniciar(VERDE_C);
    printf("  |  [1] Jogar         - Voce adivinha o codigo   |\n");
    corFinalizar();
    corIniciar(MAGENTA_C);
    printf("  |  [2] Modo IA       - Cipher adivinha o seu    |\n");
    corFinalizar();
    corIniciar(AMARELO_C);
    printf("  |  [3] Ver ranking   - Hall dos Hackers         |\n");
    corFinalizar();
    corIniciar(VERMELHO);
    printf("  |  [0] Sair          - Encerrar terminal        |\n");
    corFinalizar();
    corIniciar(CIANO NEGRITO);
    printf("  +===============================================+\n");
    corFinalizar();

    do {
        imprimirCor(BRANCO, "  Escolha uma opcao > ");
        fflush(stdout);
        st = lerInteiro(0, 3, &opcao);
        if (st == ENTRADA_INVALIDA) {
            imprimirCor(VERMELHO, "  [!] Opcao invalida! Digite 0, 1, 2 ou 3.\n");
        }
    } while (st == ENTRADA_INVALIDA);
    return st == ENTRADA_OK ? opcao : 0;
}

void executarOpcao(int opcao, Ranking *ranking) {
    switch (opcao) {
    case 1:
        uiLimparTela();
        (void)jogarHumano(ranking);
        uiPressioneEnter();
        uiLimparTela();
        break;
    case 2:
        uiLimparTela();
        (void)jogarIA();
        uiPressioneEnter();
        uiLimparTela();
        break;
    case 3:
        uiLimparTela();
        rankingExibir(ranking);
        uiPressioneEnter();
        uiLimparTela();
        break;
    case 0:
        uiFalar(VERMELHO, "\n  Encerrando terminal... ate logo!\n");
        break;
    default:
        break;
    }
}
