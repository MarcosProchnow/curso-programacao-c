#include <stdio.h>

int main(void)
{
    int nota;
    do
    {
        printf("Digite uma nota de 0 a 10: ");
        scanf("%d", &nota);
    } while (nota < 0 || nota > 10);
    printf("Nota aceita: %d\n", nota);
    int opcao;
    do
    {
        printf("1 - Novo chamado\n2 - Sair\nEscolha: ");
        scanf("%d", &opcao);
    } while (opcao != 2);
    printf("Ate logo\n");
    return 0;
}
