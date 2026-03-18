#include<stdlib.h>
#include<stdio.h>
#include <time.h>
#include<math.h>
#define LINHAS 15
#define COLUNAS 2
#define MAX_PONTOS 100
int i, j;
float ErroMedio=0.0, somatoria = 0.0, somaux;
typedef struct{
    int n;
    int m;
    int g;

}config;


void lerinput(float pontos[][COLUNAS], config *cfg){
    FILE *input = fopen("config/input.dat","r");
    if (input==NULL){
        printf("Arquivo não encontrado!\n");
        exit(1);
    }

    fscanf(input, "%d %d %d", &cfg->n, &cfg->m, &cfg->g);

    for (int i = 0; i < cfg->n; i++){
        fscanf(input, "%f %f", &pontos[i][0], &pontos[i][1]);
    
    }
    fclose(input);
       
}

void gerarpopulacao(float populacao[LINHAS][COLUNAS]){
    
    for(i=0;i<LINHAS;i++){
        for(j=0;j<COLUNAS;j++){
            populacao[i][j] =((float)rand() / RAND_MAX) * 10.0f + 0.0f;
        }

    }
}

void calcularfitness(float populacao[LINHAS][COLUNAS], float pontos[][COLUNAS], float fitness[LINHAS], config *cfg){

    printf("n=%d m=%d g=%d\n", cfg->n, cfg->m, cfg->g);

    for(i = 0;i<LINHAS;i++){
        float a = populacao[i][0];
        float b = populacao[i][1];
        somatoria=0.0;
        somaux =0.0;
                printf("individuo %d: a=%.2f b=%.2f\n", i, a, b);


        for(j = 0; j<cfg->n;j++){
            float x = pontos[j][0];
            float y = pontos[j][1];
            if(i == 0 && j < 3)
                printf("  ponto %d: x=%.2f y=%.2f\n", j, x, y);
            somaux = (a*x+b);
            somaux = y-somaux;
            somaux = fabsf(somaux);
            somatoria += somaux;
            
        }
        ErroMedio = (somatoria/ cfg->n );
        fitness[i] = 10.0f /(1 + sqrtf(ErroMedio));
                printf("  somatoria=%.2f ErroMedio=%.2f fitness=%.4f\n", somatoria, ErroMedio, fitness[i]);

    }

    FILE *output = fopen("config/output.dat","w");
    if (output==NULL){
        printf("Arquivo não encontrado!\n");
        exit(1);
    }

    for (i = 0; i < cfg->m; i++){
        fprintf(output, "%.2f\n", fitness[i]);
    
    }
    fclose(output);


    

}



int main(){
    config cfg;
    srand(time(NULL));
    float populacao[LINHAS][COLUNAS];
    float pontos[MAX_PONTOS][COLUNAS];
    float fitness[LINHAS];
    lerinput(pontos, &cfg);
    gerarpopulacao(populacao);
    calcularfitness(populacao,pontos,fitness, &cfg);

    printf("Pessoa\n");
 
    for (i = 0; i < LINHAS; i++) {
            printf("  %d  (%.1f , %.1f, %.1f)\n", i+1, populacao[i][0], populacao[i][1], fitness[i]);
        }
    
    

    return 0;
}