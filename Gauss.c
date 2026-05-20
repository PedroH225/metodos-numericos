#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Matriz
{
    float **matriz;
    int numLinhas;
    int numColunas;
};

struct Result
{
    int sucesso;
    float valor;
};

void adquirirFuncoes(struct Matriz *matriz);
void imprimirMatriz(struct Matriz *matriz);
void criarMatriz(struct Matriz *matriz, int tamanhoLinha, int tamanhoColuna);
void liberarMatriz(struct Matriz *m);
void executarGauss(struct Matriz *m);
int remanejarMatriz(struct Matriz *m, int k);
struct Result identificarMultiplicador(struct Matriz *m, int k, int linhaAlvo);
void eliminarLinha(struct Matriz *m, float multiplicador, int k, int linhaAlvo);
float* funcaoX(struct Matriz *m);
void printX(float *x, int n);
void pausar();

int main() {
    struct Matriz matriz;

    adquirirFuncoes(&matriz);
    imprimirMatriz(&matriz);

    executarGauss(&matriz);
    
    liberarMatriz(&matriz);
    return 0;
}

void executarGauss(struct Matriz *m) {
    for (int k = 0; k < m->numLinhas - 1; k++)
    {
        int linhaAlvo = k + 1;
        for (linhaAlvo; linhaAlvo < m->numLinhas; linhaAlvo++)
        {
            struct Result result = identificarMultiplicador(m, k, linhaAlvo);
            if (!result.sucesso)
            {
                printf("(K-%d)Pivô inexistente.", k+1);
                return;
            }

            float multiplicador = result.valor;

            eliminarLinha(m, multiplicador, k, linhaAlvo);

            printf("(K-%d)Linha %d:", k+1, linhaAlvo);
            imprimirMatriz(m);
        }
    }
    float *result = funcaoX(m);
    printX(result, m->numColunas - 1);
    free(result);
}

void eliminarLinha(struct Matriz *m, float multiplicador, int k, int linhaAlvo) {
    for (int j = 0; j < m->numColunas; j++)
    {
        m->matriz[linhaAlvo][j] -= multiplicador * m->matriz[k][j]; 
    }
}

struct Result identificarMultiplicador(struct Matriz *m, int k, int linhaAlvo) {
    struct Result result;
    if (m->matriz[k][k] == 0.0)
    {
        result.sucesso = remanejarMatriz(m, k);
        result.valor = 0.0;
        return result;
    } 
    result.sucesso = 1;
    result.valor = m->matriz[linhaAlvo][k] / m->matriz[k][k];

    return result;
    
}

int remanejarMatriz(struct Matriz *m, int k)
{
    int sucesso = 0;
    for (int i = k + 1; i < m->numLinhas; i++)
    {
        if (m->matriz[i][k] != 0.0)
        {
            float *temp = m->matriz[k];
            m->matriz[k] = m->matriz[i];
            m->matriz[i] = temp;

            sucesso = 1;
            break;
        }
    }

    return sucesso;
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
                printf("B\%d: ", i+1);
            } 
            else 
            {
                printf("x%d: ", j+1);
            }
            scanf("%f", &matriz->matriz[i][j]); 
        }
    }
    getchar();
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
    pausar();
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

float* funcaoX(struct Matriz *m)
{
    int n = m->numLinhas;

    float *x = malloc(n * sizeof(float));

    for (int i = n - 1; i >= 0; i--)
    {
        float soma = m->matriz[i][n]; // termo independente

        for (int j = i + 1; j < n; j++)
        {
            soma -= m->matriz[i][j] * x[j];
        }

        x[i] = soma / m->matriz[i][i];
    }

    return x;
}

void printX(float *x, int n)
{
    printf("Resultado: \n");
    for (int i = 0; i < n; i++)
    {
        printf("x%d = %.3f\n", i, x[i]);
    }
}

void pausar() {
    printf("\n\n");
    printf("Pressione ENTER para continuar...");
    getchar();
    printf("\n\n");
}