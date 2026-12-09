#include <stdio.h>

#include "functions-team-1.h"

/* ========== Funcionalidades mínimas, 1 a 4 (Integrante 2) ========== */

/**
 * @brief Soma todos os elementos do vetor e mostra o resultado.
 * @param vetor vetor de inteiros
 */
void mostrarSoma(const int vetor[])
{
    int i;
    long long soma = 0; /* acumulador da soma */

    for (i = 0; i < TAMANHO; i++) {
        soma = soma + vetor[i]; /* adiciona cada elemento ao total */
    }

    printf("Soma: %lld\n", soma);
}

/**
 * @brief Procura o menor número do vetor e imprime-o.
 * @param vetor vetor de inteiros
 */
void mostrarMinimo(const int vetor[])
{
    int i;
    int min = vetor[0]; /* assume que o primeiro é o menor */

    for (i = 1; i < TAMANHO; i++) {
        if (vetor[i] < min) { /* atualiza se encontrar um valor mais pequeno */
            min = vetor[i];
        }
    }

    printf("Mínimo: %d\n", min);
}

/**
 * @brief Mostra os elementos maiores que 2 e divisíveis por 5.
 * @param vetor vetor de inteiros
 */
void mostrarDivisiveisPorCinco(const int vetor[])
{
    int i;
    int encontrou = 0; /* flag para saber se encontrou algum número */

    printf("Maiores que 2 e divisíveis por 5: ");

    for (i = 0; i < TAMANHO; i++) {
        if (vetor[i] > 2 && vetor[i] % 5 == 0) { /* resto da divisão por 5 tem de ser 0 */
            printf("%d ", vetor[i]);
            encontrou = 1;
        }
    }

    if (encontrou == 0) {
        printf("nenhum");
    }

    printf("\n");
}

/**
 * @brief Calcula o cubo do primeiro e do último elemento do vetor.
 * @param vetor vetor de inteiros
 */
void mostrarCubos(const int vetor[])
{
    long long c1, c2; /* long long evita overflow com valores grandes */

    c1 = (long long)vetor[0] * vetor[0] * vetor[0];                               /* cubo do primeiro */
    c2 = (long long)vetor[TAMANHO - 1] * vetor[TAMANHO - 1] * vetor[TAMANHO - 1]; /* cubo do último */

    printf("Cubo do primeiro (%d): %lld\n", vetor[0], c1);
    printf("Cubo do último (%d): %lld\n", vetor[TAMANHO - 1], c2);
}
