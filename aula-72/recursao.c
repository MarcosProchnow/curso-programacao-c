#include <stdio.h>

int fatorial(int n)
{
    if (n <= 1)
    {
        return 1;
    }
    return n * fatorial(n - 1);
}

void contagem(int n)
{
    if (n == 0)
    {
        printf("decolar\n");
        return;
    }
    printf("descendo %d, n mora em %p\n", n, (void *)&n);
    contagem(n - 1);
    printf("subindo %d\n", n);
}

int main(void)
{
    printf("5! = %d\n", fatorial(5));
    contagem(3);
    return 0;
}
