#include <stdio.h>

int main(void)
{
    int quantidade = 3;
    double preco = 4.5;
    printf("Produto: %s\n", "Caderno");
    printf("Quantidade: %d\n", quantidade);
    printf("Preco: R$ %.2f\n", preco);
    printf("Total: R$ %.2f\n", quantidade * preco);
    printf("Desconto de 10%%\n");
    printf("Nome\tQtd\n");
    printf("%-10s|%5d|\n", "Caderno", quantidade);
    printf("%8.3f|\n", 3.14159);
    printf("Aspas: \"ola\" e barra: \\\n");
    printf("Corrigido: %.1f\n", 3.5);
    return 0;
}
