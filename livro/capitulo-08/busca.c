#include <stdio.h>

int linear(const int v[], int n, int alvo, int *passos) {
    for (int i = 0; i < n; i++) {
        (*passos)++;
        if (v[i] == alvo) {
            return i;
        }
    }
    return -1;
}

int binaria(const int v[], int n, int alvo, int *passos) {
    int ini = 0, fim = n - 1;
    while (ini <= fim) {
        int meio = ini + (fim - ini) / 2;
        (*passos)++;
        if (v[meio] == alvo) {
            return meio;
        }
        if (v[meio] < alvo) {
            ini = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

int main(void) {
    int v[1000], a = 0, b = 0;
    for (int i = 0; i < 1000; i++) {
        v[i] = i * 2;
    }
    printf("linear: posição %d", linear(v, 1000, 1998, &a));
    printf(", %d passos\n", a);
    printf("binária: posição %d", binaria(v, 1000, 1998, &b));
    printf(", %d passos\n", b);
    return 0;
}
