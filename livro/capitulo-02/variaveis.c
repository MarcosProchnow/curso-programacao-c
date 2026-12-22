#include <stdio.h>

int main(void) {
    int idade = 30;
    double altura = 1.75;
    char inicial = 'M';

    idade = idade + 1;
    printf("idade: %d\n", idade);
    printf("altura: %.2f\n", altura);
    printf("inicial: %c\n", inicial);
    return 0;
}
