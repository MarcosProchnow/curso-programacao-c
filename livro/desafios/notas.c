#include <stdio.h>

int main(void) {
    int valor = 0;

    if (scanf("%d", &valor) != 1) {
        return 1;
    }
    printf("notas de 50: %d\n", valor / 50);
    valor = valor % 50;
    printf("notas de 20: %d\n", valor / 20);
    valor = valor % 20;
    printf("notas de 10: %d\n", valor / 10);
    printf("sobram: %d\n", valor % 10);
    return 0;
}
