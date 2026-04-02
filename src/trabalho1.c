#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#define COLUNAS 2

//---------------- Variáveis globais -------------------------------
float ErroMedio = 0.0, somatoria = 0.0, somaux;

typedef struct
{
    int n;
    int m;
    int g;

} config;

typedef struct
{
    float a, b, fitness;
} pessoa;

//----------------função para ler o arquivo com as configurações----------------------------- 
void lerconfig(config *cfg){
    FILE *input = fopen("config/input.dat", "r");
    if (input == NULL)
    {
        printf("Arquivo não encontrado!\n");
        exit(1);
    }

    fscanf(input, "%d %d %d", &cfg->n, &cfg->m, &cfg->g);
    fclose(input);

}
//------------------- função para ler os pontos x y --------------------
void lerinput(float pontos[][COLUNAS], config *cfg)
{
    FILE *input = fopen("config/input.dat", "r");
    if (input == NULL)
    {
        printf("Arquivo não encontrado!\n");
        exit(1);
    }
    int tmp1, tmp2, tmp3;
    fscanf(input, "%d %d %d", &tmp1, &tmp2, &tmp3);

    for (int i = 0; i < cfg->n; i++)
    {
        fscanf(input, "%f %f", &pontos[i][0], &pontos[i][1]);
    }
    fclose(input);
}
//------------------- função printar o melhor indiviuo de cada geração no output --------------------
void output(config *cfg, pessoa *populacao, float pontos[][COLUNAS], int g)
{
    FILE *arq = fopen("config/output.dat", "a");
    if (arq == NULL)
    {
        printf("Arquivo não encontrado!\n");
        exit(1);
    }

    float a = populacao[0].a;
    float b = populacao[0].b;
    float fitness = populacao[0].fitness;

    float soma = 0.0f;
    for (int i = 0; i < cfg->n; i++)
    {
        float x = pontos[i][0];
        float y = pontos[i][1];
        soma += fabsf(y - (a * x + b));
    }
    float erro = soma / cfg->n;
    fprintf(arq, "Geracao %d: a=%.4f b=%.4f fitness=%.4f erro=%.4f\n", g+1, a, b, fitness, erro);
    fflush(arq);
    fclose(arq);
}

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
        somatoria = 0.0;
        somaux = 0.0;

        for (int j = 0; j < cfg->n; j++)
        {
            float x = pontos[j][0];
            float y = pontos[j][1];
            somaux = (a * x + b);
            somaux = y - somaux;
            somaux = fabsf(somaux);
            somatoria += somaux;
        }
        ErroMedio = (somatoria / cfg->n);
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

//------------------- função para limpar o output do programa passado --------------------
void limpar_output()
{
    FILE *arq = fopen("config/output.dat", "w");
    if (arq == NULL)
    {
        perror("Erro ao limpar output.dat");
        exit(1);
    }
    fclose(arq);
}

int main()
{
    srand(2704);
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

    free(populacao);
    return 0;
}