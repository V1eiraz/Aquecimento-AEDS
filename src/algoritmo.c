#include <stdlib.h>
#include "algoritmo.h"
#include "populacao.h"
#include "arquivos.h"

//------------------- função para o crossover dos 60% melhores indivíduos -------------------
void procriar(pessoa *populacao, config *cfg, float pontos[][COLUNAS])
{
    int pais = cfg->m * 0.6;

    int indices[pais];
    for (int i = 0; i < pais; i++)
        indices[i] = i;

    for (int i = pais - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    for (int i = 0; i < pais - 1; i += 2)
    {
        int indicepai = indices[i];
        int indicemae = indices[i + 1];

        pessoa pai = populacao[indicepai];
        pessoa mae = populacao[indicemae];

        populacao[pais + i].a = pai.a;
        populacao[pais + i].b = mae.b;

        if (pais + i + 1 < cfg->m)
        {
            populacao[pais + i + 1].a = mae.a;
            populacao[pais + i + 1].b = pai.b;
        }
    }

    calcularfitness(pontos, populacao, cfg);
    ordenacao(populacao, cfg);
}

//------------------- função para a mutação dos indivíduos exceto o melhor --------------------
void mutacao(config *cfg, pessoa *populacao, float pontos[][COLUNAS])
{
    for (int x = 1; x < cfg->m; x++)
    {
        int mutacao = rand() % 2;
        if (mutacao == 0)
        {
        }
        else
        {
            int indice = rand() % 2;
            float xmen = ((float)rand() / RAND_MAX) * 6.0f - 3.0f;
            if (indice == 0)
            {
                populacao[x].a += xmen;
            }
            else
            {
                populacao[x].b += xmen;
            }
        }
    }
    calcularfitness(pontos, populacao, cfg);
    ordenacao(populacao, cfg);
}

//------------------- função para gerir as gerações de forma completamente aleatória  --------------------
void geracoes(config *cfg, pessoa *populacao, float pontos[][COLUNAS])
{
    for (int g = 0; g < cfg->g; g++)
    {

        int destino = rand() % 2;
        if (destino == 0)
        {
            mutacao(cfg, populacao, pontos);
        }
        else
        {
            procriar(populacao, cfg, pontos);
        }

        output(cfg, populacao, pontos, g);
    }
}
