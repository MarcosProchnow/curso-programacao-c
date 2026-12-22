#include <stdio.h>

int main(void) {
    int caixas = 0;
    double peso = 0.0;

    if (scanf("%d", &caixas) != 1) {
        return 1;
    }
    if (scanf("%lf", &peso) != 1) {
        return 1;
    }
    printf("peso total: %.2f kg\n", caixas * peso);
    return 0;
}
