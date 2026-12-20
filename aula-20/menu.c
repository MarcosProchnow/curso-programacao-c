#include <stdio.h>

int main(void)
{
    int opcao;
    printf("1 - Novo chamado\n");
    printf("2 - Listar chamados\n");
    printf("3 - Sair\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    switch (opcao)
    {
        case 1:
            printf("Novo chamado\n");
            break;
        case 2:
            printf("Listar chamados\n");
            break;
        case 3:
            printf("Saindo\n");
            break;
        default:
            printf("Opcao invalida\n");
            break;
    }
    return 0;
}
