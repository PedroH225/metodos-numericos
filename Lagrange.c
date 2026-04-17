#include <stdio.h>
#include <stdlib.h>

/*
Dicas:
    Ponteiros:
    float *valoresX = NULL;
    float *valoresFX = NULL;

    Acesso:
    *(valoresX+i)
    *(valoresFX+i)
*/

// Prototipo das funcoes
// Calcula o polinômio Li(x)
float calcularLi(float *valoresX, int grau, int i, float valorCalcular);

// Calcula o valor do P(x)
float calcularPx(float *valoresX, float *valoresFX, int grau, float valorCalcular);

// Exibe os valores dos Li(x)
void imprimirLIs(float *valoresX, int grau, float valorCalcular);

// Imprime a tabela com valores de x e f(x) dados
void imprimirTabela(float *valoresX, float *valoresFX, int pontos);

// Pausa funcional
void pausar();

int main()
{
    int grau, pontos;
    float *valoresX = NULL;
    float *valoresFX = NULL;
    float valorCalcular, Px;
    char resp;

    printf("Digite o grau da funcao que deseja obter: ");
    scanf("%i", &grau);

    pontos = grau + 1;

    // Alocação dinâmica dos vetores de x e f(x)
    valoresX = (float *)malloc(pontos * sizeof(float));
    valoresFX = (float *)malloc(pontos * sizeof(float));

    printf("\nInforme os pontos da tabela:\n");

    for (int i = 0; i < pontos; i++)
    {
        printf("\nx%i: ", i);
        scanf("%f", valoresX + i);

        printf("f(x%i): ", i);
        scanf("%f", valoresFX + i);
    }

    imprimirTabela(valoresX, valoresFX, pontos);

    pausar();

    do
    {
        printf("\nDigite o valor que deseja calcular: ");
        scanf("%f", &valorCalcular);

        printf("\nValores de Lk:\n");
        imprimirLIs(valoresX, grau, valorCalcular);

        Px = calcularPx(valoresX, valoresFX, grau, valorCalcular);

        printf("\nf(%.5f) = %.5f\n", valorCalcular, Px);

        printf("\nDeseja calcular outro valor (s/n)? ");
        scanf(" %c", &resp);

    } while (resp == 's' || resp == 'S');

    free(valoresX);
    free(valoresFX);

    return 0;
}

void imprimirTabela(float *valoresX, float *valoresFX, int pontos) {
    printf("\nTabela:\n");
    printf("I |\tx\t|\tf(x)\t|\n");
    printf("--+---------------+---------------+\n");

    for (int i = 0; i < pontos; i++)
    {
        printf("%i |\t%.5f\t|\t%.5f\t|\n", i, *(valoresX+i), *(valoresFX+i));
    }
}

float calcularLi(float *valoresX, int grau, int i, float valorCalcular)
{
    int j;
    float Li = 1;

    for (j = 0; j <= grau; j++)
    {
        if (i != j)
        {
            Li = Li * ((valorCalcular - *(valoresX + j)) /
                       (*(valoresX + i) - *(valoresX + j)));
        }
    }

    return Li;
}

float calcularPx(float *valoresX, float *valoresFX, int grau, float valorCalcular)
{
    int i;
    float Px = 0;

    for (i = 0; i <= grau; i++)
    {
        Px = Px + calcularLi(valoresX, grau, i, valorCalcular) * (*(valoresFX + i));
    }

    return Px;
}

void imprimirLIs(float *valoresX, int grau, float valorCalcular)
{
    int i;

    for (i = 0; i <= grau; i++)
    {
        printf("L%i = %.5f\n", i, calcularLi(valoresX, grau, i, valorCalcular));
    }
}

void pausar()
{   
    getchar();
    printf("\nPressione ENTER para continuar...");
    getchar();
}