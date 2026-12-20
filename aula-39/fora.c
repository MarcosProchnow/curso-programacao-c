#include <stdio.h>

int main(void)
{
    int notas[5] = {7, 9, 5, 10, 8};
    int soma = 0;
    for (int i = 0; i < 5; i++)
    {
        soma += notas[i];
    }
    printf("Soma: %d\n", soma);
    return 0;
}
