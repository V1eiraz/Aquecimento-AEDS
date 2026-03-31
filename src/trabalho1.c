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

typedef struct{
    float a, b, fitness;
}pessoa;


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

void output(config *cfg, pessoa *populacao, float pontos[][COLUNAS], int geracao) {
    FILE *arq = fopen("config/output.dat", "a");
    if (arq == NULL) {
        printf("Arquivo não encontrado!\n");
        exit(1);
    }

    float a = populacao[0].a;
    float b = populacao[0].b;
    float fitness = populacao[0].fitness;

    float soma = 0.0f;
    for (int i = 0; i < cfg->n; i++) {
        float x = pontos[i][0];
        float y = pontos[i][1];
        soma += fabsf(y - (a * x + b));
    }
    float erro = soma / cfg->n;
    fprintf(arq, "Geracao %d: a=%.4f b=%.4f fitness=%.4f erro=%.4f\n", geracao, a, b, fitness, erro);
    fflush(arq);
    fclose(arq);
}

void gerarpopulacao(pessoa *populacao){
    
    for(i=0;i<LINHAS;i++){
        
            populacao[i].a = ((float)rand() / RAND_MAX) * 20.0f - 10.0f;
            populacao[i].b = ((float)rand() / RAND_MAX) * 20.0f - 10.0f;
    }    
    
}

void calcularfitness(float pontos[][COLUNAS], pessoa *populacao, config *cfg){


    for(i = 0;i<cfg->m;i++){
        float a = populacao[i].a;
        float b = populacao[i].b;
        somatoria=0.0;
        somaux =0.0;

        for(j = 0; j<cfg->n;j++){
            float x = pontos[j][0];
            float y = pontos[j][1];
                somaux = (a*x+b);
                somaux = y-somaux;
                somaux = fabsf(somaux);
                somatoria += somaux;
            
        }
        ErroMedio = (somatoria/ cfg->n );
        populacao[i].fitness = 10.0f /(1 + sqrtf(ErroMedio));
    }

}

void ordenacao(pessoa *populacao, config *cfg){
    for(int i = 0; i < cfg->m - 1; i++){
        for(int j = 1; j < cfg->m - i; j++){
            if(populacao[j-1].fitness < populacao[j].fitness){
                pessoa aux = populacao[j-1];
                populacao[j-1] = populacao[j];
                populacao[j] = aux;
            }
        }
    }
}

void procriar(pessoa *populacao, config *cfg,float pontos[][COLUNAS]){

    for (i=cfg->m/2; i < cfg->m;i++){
        int indicepai = rand() % (cfg->m/2);
        int indicemae;
        do {
            indicemae = rand() % (cfg->m/2);
        }   
        while(indicemae == indicepai);

        pessoa pai = populacao[indicepai];
        pessoa mae = populacao[indicemae];

        populacao[i].a = pai.a;
        populacao[i].b = mae.b;

    }
    
    calcularfitness(pontos, populacao, cfg);
    ordenacao(populacao, cfg);

}

void geracoes(config *cfg, pessoa *populacao, float pontos[][COLUNAS]){
    for(int g =0; g<cfg->g;g++){
        int geracao = g ;
        if(geracao%2==0){
            for(int h = 0;h <cfg->m;h ++){
                float xmena = ((float)rand() / RAND_MAX) * 1.0f - 0.5f;
                float xmenb = ((float)rand() / RAND_MAX) * 1.0f - 0.5f;
                populacao[h].a += xmena;
                populacao[h].b += xmenb;
            }
            calcularfitness(pontos, populacao, cfg);
            ordenacao(populacao, cfg);
            
        }
        else{
            procriar(populacao, cfg, pontos);
        }

        output(cfg,populacao,pontos,geracao);

    }

}

void limpar_output() {
    FILE *arq = fopen("config/output.dat", "w");
    if (arq == NULL) {
        perror("Erro ao limpar output.dat");
        exit(1);
    }
    fclose(arq);
}


int main(){
    srand(67);
    config cfg;
    float pontos[MAX_PONTOS][COLUNAS];

    lerinput(pontos, &cfg);
    pessoa *populacao = malloc(cfg.m * sizeof(pessoa));
    if (populacao == NULL) {
        printf("Erro de alocação!\n");
        return 1;
    }
    gerarpopulacao(populacao);
    calcularfitness(pontos,populacao, &cfg);
    ordenacao(populacao,&cfg);
    limpar_output();
    geracoes(&cfg, populacao, pontos);
    
    free(populacao);
    return 0;
}