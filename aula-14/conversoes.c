#include <stdio.h>

int main(void)
{
    int inteiro = 7;
    double real = inteiro;
    printf("int para double: %.1f\n", real);
    double pi = 3.99;
    int truncado = pi;
    printf("double para int: %d\n", truncado);
    int total = 15;
    int qtd = 2;
    double errada = total / qtd;
    printf("Media errada: %.1f\n", errada);
    double certa = (double)total / qtd;
    printf("Media certa: %.1f\n", certa);
    int pontos = 47;
    int maximo = 60;
    printf("Percentual: %.2f\n", pontos * 100.0 / maximo);
    int pequeno = (int)3.9;
    printf("%d\n", pequeno);
    return 0;
}
