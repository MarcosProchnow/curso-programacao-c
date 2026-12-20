#include <stdio.h>

int main(void)
{
    int idade = 25;
    int tem_carteira = 1;
    if (idade >= 18 && tem_carteira)
    {
        printf("Pode dirigir\n");
    }
    int dia = 7;
    if (dia == 6 || dia == 7)
    {
        printf("Fim de semana\n");
    }
    if (!tem_carteira)
    {
        printf("Sem carteira\n");
    }
    int a = 10;
    int b = 0;
    if (b != 0 && a / b > 2)
    {
        printf("Razao maior que 2\n");
    }
    else
    {
        printf("Divisao evitada\n");
    }
    return 0;
}
