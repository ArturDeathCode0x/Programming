#ifndef UI_H
#define UI_H

void uiPausa(long ms);
void uiFalar(const char *cor, const char *texto);
void uiBarra(const char *cor, const char *rotulo, int duracaoMs);
const char *uiTemperatura(int distancia, int maximo, const char **rotulo);

void uiLimparTela(void);
void uiSeparador(void);
void uiPressioneEnter(void);
void uiCabecalho(const char *cor, const char *titulo);

#endif
