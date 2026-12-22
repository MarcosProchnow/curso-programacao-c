#include <stdio.h>

/* Exige n maior ou igual a zero. */
int soma_algarismos(int n) {
    if (n < 10) {
        return n;
    }
    return n % 10 + soma_algarismos(n / 10);
}

int main(void) {
    printf("%d\n", soma_algarismos(1234));
    return 0;
}
