#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1: leu; 0: linha inválida; EOF: fim ou erro de leitura */
int ler_int(int *saida) {
    char linha[32];
    if (fgets(linha, sizeof linha, stdin) == NULL) {
        return EOF;
    }
    if (strchr(linha, '\n') == NULL) {
        int c, sobra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            sobra = 1;
        }
        if (sobra) {
            return 0;
        }
    }
    linha[strcspn(linha, "\n")] = '\0';

    char *fim;
    errno = 0;
    long n = strtol(linha, &fim, 10);
    if (fim == linha || *fim != '\0' || errno == ERANGE
        || n < INT_MIN || n > INT_MAX) {
        return 0;
    }
    *saida = (int)n;
    return 1;
}

int main(void) {
    int n = 0, lido;

    while ((lido = ler_int(&n)) == 0) {
        printf("inválido, digite outro\n");
    }
    if (lido == EOF) {
        return 1;
    }
    printf("lido: %d\n", n);
    return 0;
}
