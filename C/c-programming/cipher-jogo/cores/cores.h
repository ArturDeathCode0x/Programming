#ifndef CORES_H
#define CORES_H

/* Cores ANSI para o terminal */
#define RESET       "\033[0m"
#define NEGRITO     "\033[1m"

/* Cores normais */
#define VERMELHO    "\033[31m"
#define VERDE       "\033[32m"
#define AMARELO     "\033[33m"
#define AZUL        "\033[34m"
#define MAGENTA     "\033[35m"
#define CIANO       "\033[36m"
#define BRANCO      "\033[37m"

/* Cores claras (bright) */
#define VERMELHO_C  "\033[91m"
#define VERDE_C     "\033[92m"
#define AMARELO_C   "\033[93m"
#define AZUL_C      "\033[94m"
#define MAGENTA_C   "\033[95m"
#define CIANO_C     "\033[96m"
#define BRANCO_C    "\033[97m"

void corIniciar(const char *cor);
void corFinalizar(void);
void imprimirCor(const char *cor, const char *texto);

#endif
