#include <stdbool.h>
#include <stdio.h>

int main(void) {
    bool continuar = true;
    int chamados = 0;

    while (continuar) {
        int opcao = 0;
        if (scanf("%d", &opcao) != 1) {
            return 1;
        }
        switch (opcao) {
        case 0:
            continuar = false;
            break;
        case 1:
            chamados++;
            printf("abertos: %d\n", chamados);
            break;
        default:
            printf("opção %d não existe\n", opcao);
        }
    }
    printf("até logo\n");
    return 0;
}
