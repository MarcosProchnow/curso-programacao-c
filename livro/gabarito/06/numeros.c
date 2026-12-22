#include "numeros.h"

int eh_primo(int n) {
    if (n <= 1) {
        return 0;
    }
    /* o mesmo que i * i <= n, sem risco de estouro */
    for (int i = 2; i <= n / i; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

/* Euclides: mdc(a, b) é igual a mdc(b, a % b). */
int mdc(int a, int b) {
    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        b = -b;
    }
    while (b != 0) {
        int resto = a % b;
        a = b;
        b = resto;
    }
    return a;
}

int soma_divisores(int n) {
    int soma = 0;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            soma += i;
        }
    }
    return soma;
}
