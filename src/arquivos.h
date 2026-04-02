#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "variaveis.h"

void lerconfig(config *cfg);
void lerinput(float pontos[][COLUNAS], config *cfg);
void output(config *cfg, pessoa *populacao, float pontos[][COLUNAS], int g);
void limpar_output();

#endif
