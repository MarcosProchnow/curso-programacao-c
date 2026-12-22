#include <stdio.h>

void ordenar(int v[], int aux[], int ini, int fim) {
    if (fim - ini < 2) {
        return;
    }
    int meio = ini + (fim - ini) / 2;
    ordenar(v, aux, ini, meio);
    ordenar(v, aux, meio, fim);

    int i = ini, j = meio;
    for (int k = ini; k < fim; k++) {
        if (i < meio && (j >= fim || v[i] <= v[j])) {
            aux[k] = v[i++];
        } else {
            aux[k] = v[j++];
        }
    }
    for (int k = ini; k < fim; k++) {
        v[k] = aux[k];
    }
}

int main(void) {
    int v[] = {35, 12, 48, 5, 27, 60, 18}, aux[7];

    ordenar(v, aux, 0, 7);
    for (int i = 0; i < 7; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
    return 0;
}
