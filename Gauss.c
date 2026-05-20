#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Matriz
{
    float **matriz;
    int numLinhas;
    int numColunas;
};

void adquirirFuncoes(struct Matriz *matriz);
void imprimirMatriz(struct Matriz *matriz);
void criarMatriz(struct Matriz *matriz, int tamanhoLinha, int tamanhoColuna);
void liberarMatriz(struct Matriz *m);
void pausar();

int main() {
    struct Matriz matriz;

    adquirirFuncoes(&matriz);
    imprimirMatriz(&matriz);
    
    liberarMatriz(&matriz);
    return 0;
}

void adquirirFuncoes(struct Matriz *matriz) {
    int grau;
    printf("Informe o grau da funcao: ");
    scanf("%d", &grau);
    
    int tamanhoLinha = grau + 1;
    int tamanhoColuna = grau + 2; 

    criarMatriz(matriz, tamanhoLinha, tamanhoColuna);    

    for (int i = 0; i < matriz->numLinhas; i++)
    {
        printf("\nFuncao %d:\n", i+1);
        for (int j = 0; j < matriz->numColunas; j++)
        {
            if (j+1 == matriz->numColunas)
            {
                printf("B^%d: ", i+1);
            } 
            else 
            {
                printf("x^%d: ", j);
            }
            scanf("%f", &matriz->matriz[i][j]); 
        }
    }
}

void imprimirMatriz(struct Matriz *m)
{
    printf("\nMatriz:\n\n");

    for (int i = 0; i < m->numLinhas; i++)
    {
        printf("|");

        for (int j = 0; j < m->numColunas - 1; j++)
        {
            printf("%10.3f ", m->matriz[i][j]);
        }

        printf("| %10.3f |\n", m->matriz[i][m->numColunas - 1]);
    }
}

void criarMatriz(struct Matriz *matriz, int tamanhoLinha, int tamanhoColuna) 
{
    matriz->matriz = malloc(tamanhoLinha * sizeof(float *));
    matriz->numLinhas = tamanhoLinha;
    matriz->numColunas = tamanhoColuna;
    for (int i = 0; i < matriz->numLinhas; i++) 
    {
        matriz->matriz[i] = malloc(matriz->numColunas * sizeof(float));
    }
}

void liberarMatriz(struct Matriz *m)
{
    for (int i = 0; i < m->numLinhas; i++)
    {
        free(m->matriz[i]);
    }

    free(m->matriz);
}

void pausar() {
    printf("\n\n");
    printf("Pressione ENTER para continuar...");
    getchar();
    printf("\n\n");
}