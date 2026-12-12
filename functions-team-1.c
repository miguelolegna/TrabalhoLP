/**
 * @file functions-team-1.c
 * @brief Implementação das funções do projeto (Team 1).
 * lpA1AC2Clp
 */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "functions-team-1.h"

/* ========== Base ========== */

int lerInteiro(int *valor)
{
    char linha[100];
    char *fim;
    long numero;

    if (fgets(linha, sizeof linha, stdin) == NULL) {
        printf("\nFim da entrada. O programa vai terminar.\n");
        exit(EXIT_FAILURE);
    }

    /* Linha maior que o buffer: descarta o resto e rejeita */
    if (strchr(linha, '\n') == NULL) {
        int c;
        int sobrou = 0;

        while ((c = getchar()) != '\n' && c != EOF) {
            sobrou = 1;
        }
        if (sobrou) {
            return 0;
        }
    }

    errno = 0;
    numero = strtol(linha, &fim, 10);

    /* Não há número nenhum, ou é demasiado grande */
    if (fim == linha || errno == ERANGE || numero < INT_MIN || numero > INT_MAX) {
        return 0;
    }

    /* Depois do número só pode haver espaços (rejeita "12abc" e "12.5") */
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (*fim != '\0') {
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

void lerVetor(int vetor[], int tamanho)
{
    int i = 0;
    int valor;

    while (i < tamanho) {
        printf("Valor %d de %d (entre %d e %d): ",
               i + 1, tamanho, VALOR_MIN, VALOR_MAX);

        if (lerInteiro(&valor) && valor >= VALOR_MIN && valor <= VALOR_MAX) {
            vetor[i] = valor;
            i++; /* só avança quando o valor é válido */
        } else {
            printf("Entrada inválida. Tente novamente.\n");
        }
    }
}

void mostrarMenu(void)
{
    printf("\n========== MENU ==========\n");
    printf(" 1. Soma dos elementos\n");
    printf(" 2. Mínimo do vetor\n");
    printf(" 3. Valores maiores que 2 e divisíveis por 5\n");
    printf(" 4. Cubo do primeiro e do último elemento\n");
    printf(" 5. Vetor ordenado por ordem crescente\n");
    printf(" 6. Matriz 2x10 (original e ordenado)\n");
    printf(" 7. Ajuda\n");
    printf(" 8. Produto interno com um novo vetor\n");
    printf(" 9. Decomposição em fatores primos\n");
    printf("10. Matriz 10x10 com um novo vetor\n");
    printf("11. Determinante da matriz 10x10\n");
    printf(" 0. Sair\n");
    printf("Opção: ");
}

void mostrarAjuda(const char *programa)
{
    printf("\n========== AJUDA ==========\n");
    printf("Utilização: %s [--help]\n\n", programa);
    printf("O programa pede %d números inteiros entre %d e %d\n",
           TAMANHO, VALOR_MIN, VALOR_MAX);
    printf("e depois mostra um menu com operações sobre esses valores.\n");
    printf("Escreva o número da opção e carregue em Enter.\n");
    printf("A opção 11 só funciona depois de usar a opção 10.\n");
    printf("A opção 0 termina o programa.\n");
}

/* ========== Funcionalidades mínimas, 1 a 4 ========== */

void mostrarSoma(const int vetor[])
{
    int i;
    long long soma = 0; /* acumulador da soma */

    for (i = 0; i < TAMANHO; i++) {
        soma = soma + vetor[i];
    }

    printf("Soma: %lld\n", soma);
}

void mostrarMinimo(const int vetor[])
{
    int i;
    int min = vetor[0]; /* assume que o primeiro é o menor */

    for (i = 1; i < TAMANHO; i++) {
        if (vetor[i] < min) {
            min = vetor[i];
        }
    }

    printf("Mínimo: %d\n", min);
}

void mostrarDivisiveisPorCinco(const int vetor[])
{
    int i;
    int encontrou = 0; /* indica se já apareceu algum valor */

    printf("Maiores que 2 e divisíveis por 5: ");

    for (i = 0; i < TAMANHO; i++) {
        if (vetor[i] > 2 && vetor[i] % 5 == 0) {
            printf("%d ", vetor[i]);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("nenhum");
    }

    printf("\n");
}

void mostrarCubos(const int vetor[])
{
    long long cubo1, cubo2;
    long long ultimo = vetor[TAMANHO - 1];
    long long primeiro = vetor[0];

    cubo1 = primeiro * primeiro * primeiro;
    cubo2 = ultimo * ultimo * ultimo;

    printf("Cubo do primeiro (%d): %lld\n", vetor[0], cubo1);
    printf("Cubo do último (%d): %lld\n", vetor[TAMANHO - 1], cubo2);
}

/* ========== 5, 6 e produto interno ========== */

void ordenarVetor(const int vetor[], int ordenado[])
{
    int i, j, aux;

    for (i = 0; i < TAMANHO; i++) {
        ordenado[i] = vetor[i]; /* trabalha sobre uma cópia */
    }

    for (i = 0; i < TAMANHO - 1; i++) {
        for (j = 0; j < TAMANHO - 1 - i; j++) {
            if (ordenado[j] > ordenado[j + 1]) {
                aux = ordenado[j];
                ordenado[j] = ordenado[j + 1];
                ordenado[j + 1] = aux;
            }
        }
    }
}

void mostrarOrdenado(const int vetor[])
{
    int ordenado[TAMANHO];
    int i;

    ordenarVetor(vetor, ordenado);

    printf("Vetor ordenado:");
    for (i = 0; i < TAMANHO; i++) {
        printf(" %d", ordenado[i]);
    }
    printf("\n");
}

void mostrarMatrizOrdenada(const int vetor[])
{
    int ordenado[TAMANHO];
    int matriz[2][TAMANHO];
    int i, j;

    ordenarVetor(vetor, ordenado);

    for (j = 0; j < TAMANHO; j++) {
        matriz[0][j] = vetor[j];
        matriz[1][j] = ordenado[j];
    }

    printf("Matriz 2x%d:\n", TAMANHO);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < TAMANHO; j++) {
            printf("%4d", matriz[i][j]);
        }
        printf("\n");
    }
}

void calcularProdutoInterno(const int vetor[])
{
    int segundo[TAMANHO];
    long long produto = 0; /* local: não acumula entre chamadas */
    int i;

    printf("Introduza o segundo vetor.\n");
    lerVetor(segundo, TAMANHO);

    for (i = 0; i < TAMANHO; i++) {
        produto += (long long)vetor[i] * segundo[i];
    }

    printf("Produto interno: %lld\n", produto);
}

/* ========== Primos, matriz e determinante ========== */

void mostrarFatoresPrimos(const int vetor[])
{
    int i, divisor, atual, primeiro;

    for (i = 0; i < TAMANHO; i++) {
        atual = vetor[i];
        primeiro = 1; /* controla o separador " * " */

        printf("%d = ", vetor[i]);

        for (divisor = 2; divisor * divisor <= atual; divisor++) {
            while (atual % divisor == 0) {
                if (!primeiro) {
                    printf(" * ");
                }
                printf("%d", divisor);
                primeiro = 0;
                atual /= divisor;
            }
        }

        if (atual > 1) { /* sobra um fator primo maior */
            if (!primeiro) {
                printf(" * ");
            }
            printf("%d", atual);
        }

        printf("\n");
    }
}

void gerarMatriz(const int vetor[], int matriz[TAMANHO][TAMANHO])
{
    int segundo[TAMANHO];
    int i, j;

    printf("Introduza o novo vetor 1x%d.\n", TAMANHO);
    lerVetor(segundo, TAMANHO);

    printf("Matriz %dx%d:\n", TAMANHO, TAMANHO);
    for (i = 0; i < TAMANHO; i++) {
        for (j = 0; j < TAMANHO; j++) {
            matriz[i][j] = vetor[i] * segundo[j];
            printf("%5d", matriz[i][j]);
        }
        printf("\n");
    }
}

void mostrarDeterminante(int matriz[TAMANHO][TAMANHO])
{
    double a[TAMANHO][TAMANHO];
    double maximo = 0.0;
    double tolerancia;
    double det = 1.0;
    int i, j, k, linhaPivo;

    for (i = 0; i < TAMANHO; i++) {
        for (j = 0; j < TAMANHO; j++) {
            a[i][j] = (double)matriz[i][j];
            if (fabs(a[i][j]) > maximo) {
                maximo = fabs(a[i][j]);
            }
        }
    }
    tolerancia = 1e-9 * maximo; /* tolerância relativa ao maior elemento */

    for (j = 0; j < TAMANHO && det != 0.0; j++) {
        linhaPivo = j; /* pivô parcial: maior valor absoluto da coluna */
        for (i = j + 1; i < TAMANHO; i++) {
            if (fabs(a[i][j]) > fabs(a[linhaPivo][j])) {
                linhaPivo = i;
            }
        }

        if (fabs(a[linhaPivo][j]) <= tolerancia) {
            det = 0.0; /* pivô nulo: matriz singular */
            break;
        }

        if (linhaPivo != j) {
            for (k = 0; k < TAMANHO; k++) {
                double temp = a[j][k];
                a[j][k] = a[linhaPivo][k];
                a[linhaPivo][k] = temp;
            }
            det = -det; /* trocar linhas inverte o sinal */
        }

        det *= a[j][j];

        for (i = j + 1; i < TAMANHO; i++) {
            double fator = a[i][j] / a[j][j];
            for (k = j; k < TAMANHO; k++) {
                a[i][k] -= fator * a[j][k];
            }
        }
    }

    printf("Determinante: %.0f\n", det);
}
