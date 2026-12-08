/**
 * @file main-team-1.c
 * @brief Programa principal: argumentos, leitura do vetor e menu.
 */
#include <stdio.h>
#include <string.h>

#include "functions-team-1.h"
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief Ponto de entrada do programa.
 * @param argc Número de argumentos da linha de comandos.
 * @param argv Argumentos da linha de comandos.
 * @return 0 se terminar normalmente.
 */
int main(int argc, char *argv
    [])
{
    int vetor[TAMANHO];
    int matriz[TAMANHO][TAMANHO];
    int matrizCriada = 0;
    int opcao;
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    /* ./programa --help mostra a ajuda e termina */
    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        mostrarAjuda(argv[0]);
        return 0;
    }

    printf("Introduza %d números inteiros.\n", TAMANHO);
    lerVetor(vetor, TAMANHO);

    do {
        mostrarMenu();
        if (!lerInteiro(&opcao)) {
            opcao = -1; /* texto inválido cai no default */
        }

        switch (opcao) {
        case 1:
            mostrarSoma(vetor);
            break;
        case 2:
            mostrarMinimo(vetor);
            break;
        case 3:
            mostrarDivisiveisPorCinco(vetor);
            break;
        case 4:
            mostrarCubos(vetor);
            break;
        case 5:
            mostrarOrdenado(vetor);
            break;
        case 6:
            mostrarMatrizOrdenada(vetor);
            break;
        case 7:
            mostrarAjuda(argv[0]);
            break;
        case 8:
            calcularProdutoInterno(vetor);
            break;
        case 9:
            mostrarFatoresPrimos(vetor);
            break;
        case 10:
            gerarMatriz(vetor, matriz);
            matrizCriada = 1;
            break;
        case 11:
            if (matrizCriada) {
                mostrarDeterminante(matriz);
            } else {
                printf("Primeiro tem de gerar a matriz (opção 10).\n");
            }
            break;
        case 0:
            printf("A sair...\n");
            break;
        default:
            printf("Opção inválida.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}
