#include <stdio.h>

void mostrar(const int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partir(int v[], int ini, int fim) {
    int pivo = v[fim - 1], corte = ini;
    for (int k = ini; k < fim - 1; k++) {
        if (v[k] < pivo) {
            trocar(&v[k], &v[corte]);
            corte++;
        }
    }
    trocar(&v[corte], &v[fim - 1]);
    return corte;
}

void ordenar(int v[], int ini, int fim) {
    if (fim - ini < 2) {
        return;
    }
    int p = partir(v, ini, fim);
    ordenar(v, ini, p);
    ordenar(v, p + 1, fim);
}

int main(void) {
    int v[] = {35, 12, 48, 5, 27, 60, 18};

    int p = partir(v, 0, 7);
    printf("pivô na posição %d: ", p);
    mostrar(v, 7);
    ordenar(v, 0, p);
    ordenar(v, p + 1, 7);
    mostrar(v, 7);
    return 0;
}
