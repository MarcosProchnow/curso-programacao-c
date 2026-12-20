#include <stdio.h>

int main(void)
{
    for (int i = 1; i <= 5; i++)
    {
        printf("%d ", i);
    }
    printf("\n");
    int total = 0;
    for (int linha = 1; linha <= 3; linha++)
    {
        for (int coluna = 1; coluna <= 4; coluna++)
        {
            printf("*");
            total++;
        }
        printf("\n");
    }
    printf("Iteracoes: %d\n", total);
    return 0;
}
