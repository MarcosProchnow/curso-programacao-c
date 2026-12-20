#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned int)time(NULL));
    printf("rand():");
    for (int i = 0; i < 3; i++)
    {
        printf(" %d", rand());
    }
    printf("\n");
    printf("Dado:");
    for (int i = 0; i < 10; i++)
    {
        printf(" %d", rand() % 6 + 1);
    }
    printf("\n");
    int seis = 0;
    for (int i = 0; i < 600; i++)
    {
        if (rand() % 6 + 1 == 6)
        {
            seis++;
        }
    }
    printf("Seis em 600 lancamentos: %d\n", seis);
    if (rand() % 2 == 0)
    {
        printf("Moeda: cara\n");
    }
    else
    {
        printf("Moeda: coroa\n");
    }
    return 0;
}
