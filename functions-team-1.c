#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions-team-1.h"

/*
 * Le um numero inteiro estrito a partir do stdin (via fgets + strtol).
 * Rejeita decimais (ex: 12.5 ou 12,5), letras, strings vazias e overflows.
 * Se validar_intervalo_10_39 != 0, exige tambem que esteja entre 10 e 39.
 */
static int ler_inteiro_estrito(const char *prompt, int validar_intervalo_10_39) {
    char linha[128];

    while (1) {
        printf("%s", prompt);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            clearerr(stdin);
            printf("Erro na leitura. Tem de ser um numero inteiro. Tenta novamente.\n");
            continue;
        }

        /* Se nao houve '\n', a linha foi maior que o buffer: limpa o resto do stream */
        if (strchr(linha, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Entrada demasiado longa. Tem de ser um numero inteiro. Tenta novamente.\n");
            continue;
        }

        /* Remove '\n' e '\r' do final */
        linha[strcspn(linha, "\r\n")] = '\0';

        /* Avanca espacos em branco iniciais */
        const char *p = linha;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }

        if (*p == '\0') {
            printf("Entrada vazia. Tem de ser um numero inteiro. Tenta novamente.\n");
            continue;
        }

        errno = 0;
        char *fim = NULL;
        long valor = strtol(p, &fim, 10);

        /* Se strtol nao consumiu nada, nao e um numero */
        if (fim == p) {
            printf("Valor invalido ('%s'). Tem de ser um numero inteiro, nao letras ou decimais. Tenta novamente.\n", linha);
            continue;
        }

        /* Ignora apenas espacos a seguir ao numero; qualquer '.', ',' ou letra e rejeitado */
        while (*fim != '\0' && isspace((unsigned char)*fim)) {
            fim++;
        }

        if (*fim != '\0') {
            if (*fim == '.' || *fim == ',') {
                printf("Nao sao permitidos numeros decimais. Tem de ser um numero inteiro. Tenta novamente.\n");
            } else {
                printf("Entrada invalida ('%s'). Tem de ser apenas um numero inteiro. Tenta novamente.\n", linha);
            }
            continue;
        }

        if (errno == ERANGE || valor < INT_MIN || valor > INT_MAX) {
            printf("Numero fora dos limites de um inteiro. Tem de ser um numero inteiro. Tenta novamente.\n");
            continue;
        }

        if (validar_intervalo_10_39 && (valor < 10 || valor > 39)) {
            printf("O numero tem de ser um inteiro entre 10 e 39. Tenta novamente.\n");
            continue;
        }

        return (int)valor;
    }
}

void team1_decomposicao_primos(const int vetor_inicial[10]) {
    for (int i = 0; i < 10; i++) {
        int original = vetor_inicial[i];
        int atual = original;
        int primeiro = 1;

        printf("%d = ", original);

        if (atual < 2) {
            printf("%d\n", atual);
            continue;
        }

        for (int divisor = 2; divisor * divisor <= atual; divisor++) {
            while (atual % divisor == 0) {
                if (!primeiro) {
                    printf(" * ");
                }
                printf("%d", divisor);
                primeiro = 0;
                atual /= divisor;
            }
        }

        if (atual > 1) {
            if (!primeiro) {
                printf(" * ");
            }
            printf("%d", atual);
        }

        printf("\n");
    }
}

void team1_matriz_10x10(const int vetor_inicial[10], int matriz[10][10]) {
    int segundo_vetor[10];
    char prompt[96];

    for (int j = 0; j < 10; j++) {
        snprintf(prompt, sizeof(prompt), "Elemento %d do segundo vetor (numero inteiro 10..39): ", j + 1);
        segundo_vetor[j] = ler_inteiro_estrito(prompt, 1);
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            matriz[i][j] = vetor_inicial[i] * segundo_vetor[j];
            printf("%5d", matriz[i][j]);
        }
        printf("\n");
    }
}

double team1_determinante_gauss_10x10(const int matriz[10][10]) {
    double a[10][10];
    int sinal = 1;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            a[i][j] = (double)matriz[i][j];
        }
    }

    for (int col = 0; col < 10; col++) {
        int linha_pivo = col;
        double maior = fabs(a[col][col]);

        for (int lin = col + 1; lin < 10; lin++) {
            double candidato = fabs(a[lin][col]);
            if (candidato > maior) {
                maior = candidato;
                linha_pivo = lin;
            }
        }

        if (maior < 1e-12) {
            return 0.0;
        }

        if (linha_pivo != col) {
            for (int k = col; k < 10; k++) {
                double temp = a[col][k];
                a[col][k] = a[linha_pivo][k];
                a[linha_pivo][k] = temp;
            }
            sinal = -sinal;
        }

        for (int lin = col + 1; lin < 10; lin++) {
            double fator = a[lin][col] / a[col][col];
            a[lin][col] = 0.0;
            for (int k = col + 1; k < 10; k++) {
                a[lin][k] -= fator * a[col][k];
            }
        }
    }

    double det = (double)sinal;
    for (int i = 0; i < 10; i++) {
        det *= a[i][i];
    }

    if (fabs(det) < 1e-9) {
        det = 0.0;
    }

    return det;
}