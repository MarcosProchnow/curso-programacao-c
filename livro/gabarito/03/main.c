#include <stdio.h>

int main(void) {
    int total = 0, pessoas = 0;

    if (scanf("%d", &total) != 1) {
        return 1;
    }
    if (scanf("%d", &pessoas) != 1) {
        return 1;
    }
    int base = total / pessoas;
    int sobra = total % pessoas;

    printf("Base: R$ %d.%02d\n", base / 100, base % 100);
    printf("Pagam 1 centavo a mais: %d\n", sobra);
    return 0;
}
