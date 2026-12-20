#include <stdio.h>

int maximo(int a, int b);
double media(int a, int b);
void linha(int tamanho);
void dobrar(int n);
int sinal(int n);

int main(void)
{
    linha(20);
    printf("Maior: %d\n", maximo(7, 12));
    printf("Media: %.1f\n", media(7, 12));
    linha(20);
    int valor = 5;
    dobrar(valor);
    printf("Valor depois de dobrar: %d\n", valor);
    printf("Sinal de -8: %d\n", sinal(-8));
    printf("Sinal de 0: %d\n", sinal(0));
    printf("Sinal de 15: %d\n", sinal(15));
    return 0;
}

int maximo(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

double media(int a, int b)
{
    return (a + b) / 2.0;
}

void linha(int tamanho)
{
    for (int i = 0; i < tamanho; i++)
    {
        printf("-");
    }
    printf("\n");
}

void dobrar(int n)
{
    n = n * 2;
}

int sinal(int n)
{
    if (n < 0)
    {
        return -1;
    }
    if (n == 0)
    {
        return 0;
    }
    return 1;
}
