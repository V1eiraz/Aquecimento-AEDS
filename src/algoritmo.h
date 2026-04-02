#ifndef ALGORITMO_H
#define ALGORITMO_H

#include "variaveis.h"

void procriar(pessoa *populacao, config *cfg, float pontos[][COLUNAS]);
void mutacao(config *cfg, pessoa *populacao, float pontos[][COLUNAS]);
void geracoes(config *cfg, pessoa *populacao, float pontos[][COLUNAS]);

#endif
