#ifndef POPULACAO_H
#define POPULACAO_H

#include "variaveis.h"

void gerarpopulacao(pessoa *populacao, config *cfg);
void calcularfitness(float pontos[][COLUNAS], pessoa *populacao, config *cfg);
void ordenacao(pessoa *populacao, config *cfg);

#endif
