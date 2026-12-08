/**
 * @file functions-team-1.h
 * @brief Constantes e declarações das funções do projeto.
 */
#ifndef FUNCTIONS_TEAM_1_H
#define FUNCTIONS_TEAM_1_H

#define TAMANHO 10   /**< Número de elementos do vetor. */
#define VALOR_MIN 10 /**< Menor valor aceite. */
#define VALOR_MAX 39 /**< Maior valor aceite. */

/* ---------- Base: entrada, menu e ajuda (Integrante 1) ---------- */

/**
 * @brief Lê uma linha do teclado e tenta convertê-la num inteiro.
 * @param valor Onde fica guardado o número lido.
 * @return 1 se a linha for um inteiro válido, 0 caso contrário.
 */
int lerInteiro(int *valor);

/**
 * @brief Pede valores entre VALOR_MIN e VALOR_MAX até preencher o vetor.
 * @param vetor Vetor a preencher.
 * @param tamanho Número de elementos a ler.
 */
void lerVetor(int vetor[], int tamanho);

/** @brief Mostra o menu principal. */
void mostrarMenu(void);

/**
 * @brief Mostra a página de ajuda.
 * @param programa Nome do executável.
 */
void mostrarAjuda(const char *programa);

/* ---------- Funcionalidades mínimas, 1 a 4 (Integrante 2) ---------- */
void mostrarSoma(const int vetor[]);
void mostrarMinimo(const int vetor[]);
void mostrarDivisiveisPorCinco(const int vetor[]);
void mostrarCubos(const int vetor[]);

/* ---------- 5, 6 e produto interno (Integrante 3) ---------- */
void mostrarOrdenado(const int vetor[]);
void mostrarMatrizOrdenada(const int vetor[]);
void calcularProdutoInterno(const int vetor[]);

/* ---------- Primos, matriz 10x10 e determinante (Integrante 4) ---------- */
void mostrarFatoresPrimos(const int vetor[]);
void gerarMatriz(const int vetor[], int matriz[TAMANHO][TAMANHO]);
void mostrarDeterminante(int matriz[TAMANHO][TAMANHO]);

#endif
