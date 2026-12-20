#include <stdio.h>

int main(void)
{
    int idade = 17;
    if (idade >= 18)
    {
        printf("Maior de idade\n");
    }
    else
    {
        printf("Menor de idade\n");
    }
    int nota = 72;
    if (nota >= 90)
    {
        printf("Conceito A\n");
    }
    else if (nota >= 70)
    {
        printf("Conceito B\n");
    }
    else if (nota >= 50)
    {
        printf("Conceito C\n");
    }
    else
    {
        printf("Conceito D\n");
    }
    if (idade == 18)
    {
        printf("Agora tem 18 anos\n");
    }
    return 0;
}
