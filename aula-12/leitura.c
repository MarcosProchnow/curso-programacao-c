#include <stdio.h>

int main(void)
{
    int idade;
    printf("Digite sua idade: ");
    scanf("%d", &idade);
    printf("Voce tem %d anos\n", idade);
    double altura;
    printf("Digite sua altura: ");
    scanf("%lf", &altura);
    printf("Altura: %.2f\n", altura);
    printf("A variavel idade fica no endereco %p\n", (void *)&idade);
    return 0;
}
