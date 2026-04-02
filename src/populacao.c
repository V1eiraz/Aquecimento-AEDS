#include <stdlib.h>
#include <math.h>
#include "populacao.h"

//------------------- função para gerar a população inicialmente --------------------
void gerarpopulacao(pessoa *populacao, config *cfg)
{

    for (int i = 0; i < cfg->m; i++)
    {

        populacao[i].a = ((float)rand() / RAND_MAX) * 20.0f - 10.0f;
        populacao[i].b = ((float)rand() / RAND_MAX) * 20.0f - 10.0f;
    }
}
//------------------- função para calcular o fitness de cada indivíduo --------------------
void calcularfitness(float pontos[][COLUNAS], pessoa *populacao, config *cfg)
{

    for (int i = 0; i < cfg->m; i++)
    {
        float a = populacao[i].a;
        float b = populacao[i].b;
        float somatoria = 0.0;
        float somaux = 0.0;

        for (int j = 0; j < cfg->n; j++)
        {
            float x = pontos[j][0];
            float y = pontos[j][1];
            somaux = (a * x + b);
            somaux = y - somaux;
            somaux = fabsf(somaux);
            somatoria += somaux;
        }
        float ErroMedio = (somatoria / cfg->n);
        populacao[i].fitness = 1.0f / (1 + sqrtf(ErroMedio));
    }
}
//------------------- função para ordenar os indivíduos com base no seu fitness --------------------
void ordenacao(pessoa *populacao, config *cfg)
{
    for (int i = 0; i < cfg->m - 1; i++)
    {
        for (int j = 1; j < cfg->m - i; j++)
        {
            if (populacao[j - 1].fitness < populacao[j].fitness)
            {
                pessoa aux = populacao[j - 1];
                populacao[j - 1] = populacao[j];
                populacao[j] = aux;
            }
        }
    }
}
