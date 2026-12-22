#include <stddef.h>
#include <stdio.h>

int somar(const int *v, size_t n) {
    int soma = 0;
    for (const int *p = v; p < v + n; p++) {
        soma += *p;
    }
    return soma;
}

int main(void) {
    int v[4] = {10, 20, 30, 40};

    printf("v[2]=%d  *(v+2)=%d\n", v[2], *(v + 2));
    printf("soma=%d\n", somar(v, 4));
    return 0;
}
