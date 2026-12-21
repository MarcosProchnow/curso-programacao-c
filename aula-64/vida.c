#include <stdio.h>

int *criar_errado(void)
{
    int valor = 42;
    return &valor;
}

int *criar_estatico(void)
{
    static int valor = 42;
    return &valor;
}

void ocupar(void)
{
    int outro = 7;
    printf("outra funcao usando a pilha: %d\n", outro);
}

int main(void)
{
    int *a = criar_estatico();
    ocupar();
    printf("estatico: %d\n", *a);

    int *b = criar_errado();
    ocupar();
    printf("local: %d\n", *b);
    return 0;
}
