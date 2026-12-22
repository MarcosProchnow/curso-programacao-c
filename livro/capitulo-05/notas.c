#include <stddef.h>
#include <stdio.h>

double media(const double v[], size_t n) {
    if (n == 0) {
        return -1.0;
    }
    double soma = 0.0;
    for (size_t i = 0; i < n; i++) {
        soma += v[i];
    }
    return soma / (double)n;
}

int main(void) {
    double notas[] = {7.5, 8.0, 6.0, 9.5};
    size_t n = sizeof notas / sizeof notas[0];

    printf("primeira: %.1f\n", notas[0]);
    printf("última: %.1f\n", notas[n - 1]);
    printf("média: %.2f\n", media(notas, n));
    return 0;
}
