#include <assert.h>
#include <stdio.h>

int maior(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int maior_de_tres(int a, int b, int c) {
    return maior(maior(a, b), c);
}

int digitos(int n) {
    int total = 1;
    while (n >= 10) {
        n = n / 10;
        total++;
    }
    return total;
}

int main(void) {
    assert(maior_de_tres(1, 2, 3) == 3);
    assert(maior_de_tres(9, 2, 3) == 9);
    assert(maior_de_tres(-5, -2, -7) == -2);
    assert(digitos(0) == 1);
    assert(digitos(9) == 1);
    assert(digitos(10) == 2);
    assert(digitos(2026) == 4);
    printf("ok\n");
    return 0;
}
