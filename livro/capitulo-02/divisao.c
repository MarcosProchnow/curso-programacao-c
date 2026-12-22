#include <stdio.h>

int main(void) {
    int total = 1000, pessoas = 3;
    int base = total / pessoas;
    int sobra = total % pessoas;

    printf("cada um: %d.%02d\n", base / 100, base % 100);
    printf("centavos que sobram: %d\n", sobra);
    return 0;
}
