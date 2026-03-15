#include<stdlib.h>
#include<stdio.h>

// n== quantidade de dados, m==
int n,x, y;

int main(){
FILE *file;
file = fopen("../CONFIG/input.dat","r");

    if(file==NULL){
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }

    while(fscanf(file, "%d %d", &x, &y) != EOF){
        printf("Ponto lido %d %d \n", x,y);
    }

    




    return 0;
}