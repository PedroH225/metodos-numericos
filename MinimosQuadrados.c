#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Ponto
{
    float x;
    float y;
};

struct ListaPontos
{
    struct Ponto *pontos;
    int tamanho;
    int grau;
};

void exibirTabela(struct ListaPontos *lista);
void adquirirPontos(struct ListaPontos *lista);
void pausar();

int main() {
    struct ListaPontos lista;
    
    adquirirPontos(&lista);
    exibirTabela(&lista);

    pausar();

    free(lista.pontos);
    return 0;
}

void adquirirPontos(struct ListaPontos *lista) {
    printf("Informe o grau da funcao: ");
    scanf("%i", &lista->grau);
    
    printf("Informe o numero de pontos: ");
    scanf("%i", &lista->tamanho);
    
    lista->pontos = malloc(lista->tamanho * sizeof(struct Ponto));

    for (int i = 1; i <= lista->tamanho; i++)
    {
        printf("\nInforme o valor X do ponto %i: ", i);
        scanf("%f", &lista->pontos[i-1].x);

        printf("Informe o valor Y do ponto %i: ", i);
        scanf("%f", &lista->pontos[i-1].y);
    }

    getchar();
}

void exibirTabela(struct ListaPontos *lista)
{
    printf("\n");

    printf("+----------");

    for (int i = 0; i < lista->tamanho; i++)
    {
        printf("+----------");
    }

    printf("+\n");

        printf("|   Y      ");

    for (int i = 0; i < lista->tamanho; i++)
    {
        printf("| %8.2f ", lista->pontos[i].y);
    }

    printf("|\n");

    printf("+----------");

    for (int i = 0; i < lista->tamanho; i++)
    {
        printf("+----------");
    }

    printf("+\n");


    printf("|   X      ");

    for (int i = 0; i < lista->tamanho; i++)
    {
        printf("| %8.2f ", lista->pontos[i].x);
    }

    printf("|\n");

    printf("+----------");

    for (int i = 0; i < lista->tamanho; i++)
    {
        printf("+----------");
    }

    printf("+\n");
}

void pausar() {
    printf("\n\n");
    printf("Pressione ENTER para continuar...");
    getchar();
    printf("\n\n");
}