#include <stdio.h>

int main(void) {
    int opcao = 0;
    if (scanf("%d", &opcao) != 1) {
        return 1;
    }
    switch (opcao) {
    case 1:
        printf("cadastrar\n");
        break;
    case 2:
        printf("listar\n");
        break;
    default:
        printf("opção inválida\n");
    }
    return 0;
}
