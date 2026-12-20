#include <stdio.h>

void cabecalho(void)
{
    printf("=== Areas da casa ===\n");
}

int area(int largura, int altura)
{
    return largura * altura;
}

int main(void)
{
    cabecalho();
    printf("Sala: %d\n", area(4, 5));
    printf("Cozinha: %d\n", area(3, 3));
    printf("Quarto: %d\n", area(2, 6));
    printf("Varanda: %d\n", area(5, 2));
    return 0;
}
