#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arquivos.h"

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
