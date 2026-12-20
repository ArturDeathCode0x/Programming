#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "entrada.h"

/* Descarta o resto da linha atual para nao deixar lixo no buffer do stdin. */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* apenas consome */
    }
}

/* Le uma linha inteira com fgets e remove o '\n'. Se a linha for maior que
   o buffer, o excesso e descartado. */
StatusEntrada lerLinha(char *destino, size_t tamanho) {
    size_t len;

    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        return ENTRADA_EOF;
    }
    len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    } else {
        limparBuffer();
    }
    return ENTRADA_OK;
}

/* Le um inteiro em [minimo, maximo]. Texto nao numerico, lixo no final ou
   numero fora do intervalo viram ENTRADA_INVALIDA (nunca trava). */
StatusEntrada lerInteiro(int minimo, int maximo, int *valor) {
    char linha[32];
    char *fim;
    long n;
    StatusEntrada st = lerLinha(linha, sizeof linha);

    if (st != ENTRADA_OK) {
        return st;
    }
    n = strtol(linha, &fim, 10);
    if (fim == linha) {
        return ENTRADA_INVALIDA;
    }
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (*fim != '\0' || n < minimo || n > maximo) {
        return ENTRADA_INVALIDA;
    }
    *valor = (int)n;
    return ENTRADA_OK;
}

/* Remove espacos no inicio e no fim do texto (in-place). */
void aparar(char *texto) {
    size_t ini = 0;
    size_t fim = strlen(texto);

    while (texto[ini] != '\0' && isspace((unsigned char)texto[ini])) {
        ini++;
    }
    while (fim > ini && isspace((unsigned char)texto[fim - 1])) {
        fim--;
    }
    memmove(texto, texto + ini, fim - ini);
    texto[fim - ini] = '\0';
}

int igualIgnorandoCaso(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}
