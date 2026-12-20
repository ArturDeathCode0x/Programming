#ifndef ENTRADA_H
#define ENTRADA_H

#include <stdio.h>

/* Resultado de uma leitura: ok, texto invalido ou fim da entrada (Ctrl+D). */
typedef enum { ENTRADA_OK, ENTRADA_INVALIDA, ENTRADA_EOF } StatusEntrada;

void limparBuffer(void);
StatusEntrada lerLinha(char *destino, size_t tamanho);
StatusEntrada lerInteiro(int minimo, int maximo, int *valor);
void aparar(char *texto);
int igualIgnorandoCaso(const char *a, const char *b);

#endif
