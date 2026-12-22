#include <limits.h>
#include <stdio.h>

int dividir(int a, int b, int *quociente, int *resto) {
    if (b == 0 || (a == INT_MIN && b == -1)) {
        return 0;
    }
    *quociente = a / b;
    *resto = a % b;
    return 1;
}

int main(void) {
    int q = 0, r = 0;

    if (dividir(17, 5, &q, &r)) {
        printf("17 = 5 x %d + %d\n", q, r);
    }
    if (!dividir(1, 0, &q, &r)) {
        printf("não divide por zero\n");
    }
    return 0;
}
