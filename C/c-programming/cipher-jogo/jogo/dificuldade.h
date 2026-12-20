#ifndef DIFICULDADE_H
#define DIFICULDADE_H

/* Configuracao de uma partida: nome do nivel, maior numero possivel e
   limite de tentativas (ceil(log2(maximo))). */
typedef struct {
    const char *nome;
    int maximo;
    int tentativas;
} Dificuldade;

int calcularTentativas(int maximo);
int escolherDificuldade(Dificuldade *d);

#endif
