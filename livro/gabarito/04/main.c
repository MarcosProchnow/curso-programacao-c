#include <stdio.h>

int main(void) {
    int opcao = 0;

    do {
        printf("1 - Somar\n");
        printf("2 - Subtrair\n");
        printf("3 - Multiplicar\n");
        printf("4 - Dividir\n");
        printf("5 - Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opcao) != 1) {
            return 1;
        }

        double a = 0.0, b = 0.0;
        if (opcao >= 1 && opcao <= 4) {
            printf("Primeiro numero: ");
            if (scanf("%lf", &a) != 1) {
                return 1;
            }
            printf("Segundo numero: ");
            if (scanf("%lf", &b) != 1) {
                return 1;
            }
        }

        switch (opcao) {
        case 1:
            printf("Resultado: %.2f\n", a + b);
            break;
        case 2:
            printf("Resultado: %.2f\n", a - b);
            break;
        case 3:
            printf("Resultado: %.2f\n", a * b);
            break;
        case 4:
            if (b == 0.0) {
                printf("Divisao por zero\n");
            } else {
                printf("Resultado: %.2f\n", a / b);
            }
            break;
        case 5:
            printf("Ate logo\n");
            break;
        default:
            printf("Opcao invalida\n");
        }
    } while (opcao != 5);

    return 0;
}
