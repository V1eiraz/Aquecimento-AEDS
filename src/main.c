#include <stdlib.h>
#include <stdio.h>
#include "variaveis.h"
#include "arquivos.h"
#include "populacao.h"
#include "algoritmo.h"

int main()
{
    srand(27);
    config cfg;
    lerconfig(&cfg);
    float (*pontos)[COLUNAS] = malloc(cfg.n * sizeof(*pontos));
    if (pontos == NULL) { printf("Erro de alocação!\n"); return 1; }
    pessoa *populacao = malloc(cfg.m * sizeof(pessoa));
    if (populacao == NULL)
    {
        printf("Erro de alocação!\n");
        return 1;
    }
    lerinput(pontos, &cfg);
    gerarpopulacao(populacao, &cfg);
    calcularfitness(pontos, populacao, &cfg);
    ordenacao(populacao, &cfg);
    limpar_output();
    geracoes(&cfg, populacao, pontos);
    free(pontos);
    free(populacao);
    return 0;
}