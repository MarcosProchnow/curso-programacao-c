#include <stdio.h>

int main(void) {
    double nota = 0.0;
    if (scanf("%lf", &nota) != 1) {
        return 1;
    }
    if (nota >= 7.0) {
        printf("aprovado\n");
    } else if (nota >= 5.0) {
        printf("recuperação\n");
    } else {
        printf("reprovado\n");
    }
    return 0;
}
