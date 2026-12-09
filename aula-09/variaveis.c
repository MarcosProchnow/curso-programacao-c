#include <stdio.h>

int main(void)
{
    int idade = 25;
    double altura = 1.75;
    printf("Idade: %d\n", idade);
    printf("Altura: %.2f\n", altura);
    idade = idade + 1;
    printf("Um ano depois: %d\n", idade);
    printf("7 / 2 com int: %d\n", 7 / 2);
    printf("7.0 / 2 com double: %.1f\n", 7.0 / 2);
    int sem_valor = 0;
    printf("%d\n", sem_valor);
    return 0;
}
