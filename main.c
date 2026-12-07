#include <stdio.h>

void pedirVetor(int vetor[]) {
    // Criação do vetor original    
    for (int i = 0; i < 10; i++) {
        // Pede um número ao utilizador e em seguida verifica se está entre 10 e 39
        printf("Introduza um numero entre 10 e 39: ");
        scanf("%d", &vetor[i]);
        while (vetor[i] < 10 || vetor[i] > 39) {
            while (getchar() != '\n'); // Verifica se o utilizador introduziu um valor inválido
            printf("Valor invalido! Introduza novamente: ");
            scanf("%d", &vetor[i]);
        }
    }
}

// Funcao que ordena um vetor por ordem crescente
void ordenar(int vetor[], int ordenado[]) {

    int aux;

    // Copia os valores do vetor original para o vetor ordenado
    for (int i = 0; i < 10; i++) {
        ordenado[i] = vetor[i];
    }

    // Compara os elemnetos e troca as suas posições caso o primeiro elemento seja maior que o da segundo
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9 - i; j++) {
            if (ordenado[j] > ordenado[j + 1]) {
                aux = ordenado[j]; // Guarda temporariamente o valor do elemento atual (primeiro elemento)
                ordenado[j] = ordenado[j + 1]; // Coloca o segundo número na primeira posição
                ordenado[j + 1] = aux; // COloca o primeiro número na segunda posição
            }
        }
    }
}

int main() {
    int vetor[10]; // Vetor original com 10 posicoes
    int ordenado[10]; // Vetor que vai guardar os numeros ordenados
    int segundo_vetor[10]; // Segundo vetor para o produto interno

    int matriz[2][10]; // Matriz com 2 linhas e 10 colunas
    int op; // Variavel de escolha do utilizador
    
    int produto = 0; // Guarda o resultado do produto interno
    
    pedirVetor(vetor); // Chama a função que pede ao utilizador para introduzir os valores do vetor

    do {
        //Apresenta o menu de opções ao utilizador
        printf("\nMenu:\n");
        printf("1 - Ordenar vetor\n");
        printf("2 - Construir matriz 2x10\n");
        printf("3 - Produto interno\n");
        printf("4 - Sair\n");
        printf("Escolha uma opcao: ");
        // Lê a opção escolhida pelo utilizador
        scanf("%d", &op);
        switch (op) {
            case 1:
                // Ponto 5 das funcionalidades mínimas

                // Chama a função que ordena o vetor
                ordenar(vetor, ordenado);

                // Mostra o vetor ordenado
                printf("Vetor ordenado: ");
                for (int i = 0; i < 10; i++) {
                    printf("%d ", ordenado[i]);
                }

                break; // Sai do case 1 e volta ao menu
            case 2:
                // Ponto 6 das funcionalidades mínimas

                // Chama a função que ordena o vetor
                ordenar(vetor, ordenado);

                // A primeira linha da matriz vai ter os valores do vetor original e a segunda linha vai ter os valores do vetor ordenado
                for (int i = 0; i < 10; i++) {
                    matriz[0][i] = vetor[i];
                    matriz[1][i] = ordenado[i];
                }

                //Mostra todos os elementos da matriz
                printf("\nMatriz 2x10:\n");
                for (int i = 0; i < 2; i++) {
                    for (int j = 0; j < 10; j++) {
                        printf("%d ", matriz[i][j]);
                    }
                    printf("\n"); // Muda de linha para separar as linhas da matriz
                }

                break; // Sai do case 2 e volta ao menu
            case 3:
                // Ponto 1 da versão mais elaborada

                // Pede ao utilizador para introduzir os valores do segundo vetor
                pedirVetor(segundo_vetor);

                // 11Multiplica os elementos correspondentes dos dois vetores e soma o resultado ao produto interno
                for (int i = 0; i < 10; i++) {
                    produto = produto + vetor[i] * segundo_vetor[i];
                }
                printf("Produto interno: %d", produto); // Mostra o resultado do produto interno

                break; // Sai do case 3 e volta ao menu
            case 4:
                printf("A sair do programa..."); // Mensagem de saída do programa

                break; // Sai do case 4 e termina o programa
            default:
                printf("Opcao invalida!\n Introduza uma opcao valida."); // Caso o utilizador introduza uma opção inválida

                break; // Sai do default e volta ao menu
        }    
    } while (op != 4); // Enquanto o utilizador não escolher a opção 4, o programa continua a correr
}
