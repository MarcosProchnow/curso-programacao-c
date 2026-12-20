#include <stdio.h>

#define TAM 5

int main(void)
{
    int notas[TAM] = {7, 9, 5, 10, 8};
    printf("Primeira nota: %d\n", notas[0]);
    printf("Ultima nota: %d\n", notas[TAM - 1]);
    notas[2] = 6;
    int soma = 0;
    for (int i = 0; i < TAM; i++)
    {
        printf("notas[%d] = %d\n", i, notas[i]);
        soma += notas[i];
    }
    printf("Media: %.1f\n", (double)soma / TAM);
    int maior = notas[0];
    for (int i = 1; i < TAM; i++)
    {
        if (notas[i] > maior)
        {
            maior = notas[i];
        }
    }
    printf("Maior: %d\n", maior);
    return 0;
}
