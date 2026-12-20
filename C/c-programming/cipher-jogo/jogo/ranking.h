#ifndef RANKING_H
#define RANKING_H

#define RANKING_MAX 10
#define NOME_MAX 50
#define ARQUIVO_RANKING "ranking.txt"

typedef struct {
    char nome[NOME_MAX];
    int tentativas;
} Jogador;

/* Vetor fixo de ate 10 jogadores, sempre ordenado (menos tentativas primeiro).
   Fica dentro de uma struct para ser passado por ponteiro (sem global). */
typedef struct {
    Jogador lista[RANKING_MAX];
    int total;
} Ranking;

void rankingIniciar(Ranking *r);
int rankingCarregar(Ranking *r, const char *arquivo);
int rankingSalvar(const Ranking *r, const char *arquivo);
int rankingInserir(Ranking *r, const char *nome, int tentativas);
void rankingExibir(const Ranking *r);

#endif
