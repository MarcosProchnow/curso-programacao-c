#include <stdio.h>

int main(void) {
    int valor = 0, soma = 0;

    do {
        if (scanf("%d", &valor) != 1) {
            return 1;
        }
        soma += valor;
    } while (valor != 0);

    printf("soma: %d\n", soma);
    return 0;
}
