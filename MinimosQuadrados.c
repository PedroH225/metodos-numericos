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

void exibirTabela(struct ListaPontos *lista);
void adquirirPontos(struct ListaPontos *lista);
void criarMatriz(struct ListaPontos *lista, struct Matriz *matriz);
void preencherMatriz(struct ListaPontos *lista, struct Matriz *matriz);
float calcularPotenciaX(struct ListaPontos *lista, int potencia);
float calcularPotenciaXY(struct ListaPontos *lista, int potencia);
void imprimirMatriz(struct Matriz *m);
void liberarMatriz(struct Matriz *m);
void executarGauss(struct Matriz *m);
int remanejarMatriz(struct Matriz *m, int k);
struct Result identificarMultiplicador(struct Matriz *m, int k, int linhaAlvo);
void eliminarLinha(struct Matriz *m, float multiplicador, int k, int linhaAlvo);
float* substituicaoRegressiva(struct Matriz *m);
void montarPolinomio(float *coef, int grau);
void pausar();

int main() {
    struct ListaPontos lista;
    struct Matriz matriz;
    
    adquirirPontos(&lista);
    exibirTabela(&lista);

    criarMatriz(&lista, &matriz);
    preencherMatriz(&lista, &matriz);

    printf("\nMatriz inicial: ");
    imprimirMatriz(&matriz);

    printf("Executando eliminacao de Gauss... \n");
    executarGauss(&matriz);

    float *coef = substituicaoRegressiva(&matriz);
    montarPolinomio(coef, matriz.numLinhas - 1);
    
    free(coef);
    liberarMatriz(&matriz);
    free(lista.pontos);
    return 0;
}

void adquirirPontos(struct ListaPontos *lista) {
    while (lista->grau <= 0 || lista->grau > 5)
    {
    printf("\nInforme o grau da função(1-5): ");
    scanf("%i", &lista->grau);
    }
    
    printf("\nInforme o numero de pontos: ");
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

void criarMatriz(struct ListaPontos *lista, struct Matriz *matriz) 
{
    int tamanhoLinha = lista->grau + 1;
    int tamanhoColuna = lista->grau + 2; 
    matriz->matriz = malloc(tamanhoLinha * sizeof(float *));
    matriz->numLinhas = tamanhoLinha;
    matriz->numColunas = tamanhoColuna;

    for (int i = 0; i < tamanhoLinha; i++) 
    {
        matriz->matriz[i] = malloc(tamanhoColuna * sizeof(float));
    }
}

void preencherMatriz(struct ListaPontos *lista, struct Matriz *matriz)
{
    for (int i = 0; i < matriz->numLinhas; i++)
    {
        for (int j = 0; j < matriz->numColunas; j++)
        {
            if (j+1 == matriz->numColunas)
            {
                matriz->matriz[i][j] = calcularPotenciaXY(lista, i);
            } 
            else 
            {
                matriz->matriz[i][j] = calcularPotenciaX(lista, i+j);
            }
            
        }
    }
}

float calcularPotenciaX(struct ListaPontos *lista, int potencia) 
{
    float result = 0.0;
    for (int i = 0; i < lista->tamanho; i++)
    {
        result += pow(lista->pontos[i].x, potencia);
    } 
    return result;
}

float calcularPotenciaXY(struct ListaPontos *lista, int potencia) 
{
    float result = 0.0;
    for (int i = 0; i < lista->tamanho; i++)
    {
        result += lista->pontos[i].y * pow(lista->pontos[i].x, potencia);
    } 
    return result;
}

void imprimirMatriz(struct Matriz *m)
{
    printf("\n");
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

void liberarMatriz(struct Matriz *m)
{
    for (int i = 0; i < m->numLinhas; i++)
    {
        free(m->matriz[i]);
    }

    free(m->matriz);
}

float* substituicaoRegressiva(struct Matriz *m)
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

void montarPolinomio(float *coef, int grau)
{
    printf("Resultado: \n");
    printf("P(x) = ");

    for (int i = 0; i <= grau; i++)
    {
        if (i > 0)
            printf(" + ");

        printf("%.3f", coef[i]);

        if (i == 1)
            printf("x");
        else if (i > 1)
            printf("x^%d", i);
    }

    printf("\n");
}

void pausar() {
    printf("\n\n");
    printf("Pressione ENTER para continuar...");
    getchar();
    printf("\n\n");
}