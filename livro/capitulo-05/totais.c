#include <stdio.h>

#define DIAS 3

void totais(const int m[][DIAS], int linhas) {
    for (int l = 0; l < linhas; l++) {
        int soma = 0;
        for (int d = 0; d < DIAS; d++) {
            soma += m[l][d];
        }
        printf("setor %d: %d chamados\n", l + 1, soma);
    }
}

int main(void) {
    const int chamados[2][DIAS] = {
        {4, 7, 2},
        {1, 0, 5}
    };
    totais(chamados, 2);
    return 0;
}
