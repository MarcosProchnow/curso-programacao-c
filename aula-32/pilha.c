#include <stdio.h>

int quadrado(int x)
{
    int resultado = x * x;
    return resultado;
}

int soma_quadrados(int a, int b)
{
    int qa = quadrado(a);
    int qb = quadrado(b);
    return qa + qb;
}

int main(void)
{
    int total = soma_quadrados(3, 4);
    printf("Total: %d\n", total);
    return 0;
}
