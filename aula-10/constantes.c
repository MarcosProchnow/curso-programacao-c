#include <stdio.h>
#include <limits.h>

int main(void)
{
    const double PI = 3.14159;
    double raio = 2.0;
    printf("Area: %.2f\n", PI * raio * raio);
    char letra = 'A';
    printf("Letra: %c\n", letra);
    printf("Codigo: %d\n", letra);
    letra = letra + 1;
    printf("Proxima: %c\n", letra);
    printf("int vai de %d ate %d\n", INT_MIN, INT_MAX);
    printf("tamanho do int: %zu bytes\n", sizeof(int));
    printf("tamanho do double: %zu bytes\n", sizeof(double));
    int grande = INT_MAX;
    printf("Passou do limite: %d\n", grande + 1);

    return 0;
}
