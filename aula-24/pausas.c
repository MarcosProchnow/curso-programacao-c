#include <stdio.h>

int main(void)
{
    int soma = 0;
    for (int i = 1; i <= 10; i++)
    {
        if (i % 2 == 0)
        {
            continue;
        }
        if (i > 7)
        {
            break;
        }
        soma += i;
    }
    printf("Soma: %d\n", soma);
    return 0;
}
