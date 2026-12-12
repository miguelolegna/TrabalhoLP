/**
 * @file functions-team-1.h
 * @brief Constantes e declarações das funções do projeto (Team 1).
 */
#ifndef FUNCTIONS_TEAM_1_H
#define FUNCTIONS_TEAM_1_H

#define TAMANHO 10   /**< Número de elementos do vetor. */
#define VALOR_MIN 10 /**< Menor valor aceite. */
#define VALOR_MAX 39 /**< Maior valor aceite. */

/* ---------- Base: entrada, menu e ajuda ---------- */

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

/* ---------- Funcionalidades mínimas, 1 a 4 ---------- */

/**
 * @brief Soma todos os elementos do vetor e mostra o resultado.
 * @param vetor Vetor de inteiros com TAMANHO elementos.
 */
void mostrarSoma(const int vetor[]);

/**
 * @brief Procura o menor elemento do vetor e mostra-o.
 * @param vetor Vetor de inteiros com TAMANHO elementos.
 */
void mostrarMinimo(const int vetor[]);

/**
 * @brief Mostra os elementos maiores que 2 e divisíveis por 5.
 * @param vetor Vetor de inteiros com TAMANHO elementos.
 */
void mostrarDivisiveisPorCinco(const int vetor[]);

/**
 * @brief Calcula e mostra o cubo do primeiro e do último elemento.
 * @param vetor Vetor de inteiros com TAMANHO elementos.
 */
void mostrarCubos(const int vetor[]);

/* ---------- 5, 6 e produto interno ---------- */

/**
 * @brief Copia o vetor e ordena a cópia por ordem crescente (Bubble Sort).
 * @param vetor Vetor original (não é alterado).
 * @param ordenado Vetor onde fica o resultado ordenado.
 */
void ordenarVetor(const int vetor[], int ordenado[]);

/**
 * @brief Mostra o vetor ordenado por ordem crescente.
 * @param vetor Vetor original (não é alterado).
 */
void mostrarOrdenado(const int vetor[]);

/**
 * @brief Constrói e mostra a matriz 2x10 (linha 0 original, linha 1 ordenado).
 * @param vetor Vetor original (não é alterado).
 */
void mostrarMatrizOrdenada(const int vetor[]);

/**
 * @brief Lê um novo vetor e mostra o produto interno com o vetor original.
 * @param vetor Vetor original.
 */
void calcularProdutoInterno(const int vetor[]);

/* ---------- Primos, matriz 10x10 e determinante ---------- */

/**
 * @brief Mostra a decomposição em fatores primos de cada elemento do vetor.
 * @param vetor Vetor de inteiros com TAMANHO elementos.
 */
void mostrarFatoresPrimos(const int vetor[]);

/**
 * @brief Lê um novo vetor e gera a matriz 10x10 (vetor[i] * novo[j]).
 * @param vetor Vetor original (coluna).
 * @param matriz Matriz onde fica o resultado.
 */
void gerarMatriz(const int vetor[], int matriz[TAMANHO][TAMANHO]);

/**
 * @brief Calcula (Eliminação de Gauss) e mostra o determinante da matriz.
 * @param matriz Matriz 10x10 previamente gerada.
 */
void mostrarDeterminante(int matriz[TAMANHO][TAMANHO]);

#endif
