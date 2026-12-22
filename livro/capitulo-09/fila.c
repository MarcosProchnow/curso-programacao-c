#include <stdio.h>

#define CAP 4

typedef struct {
    int dados[CAP];
    int inicio, total;
} Fila;

int entrar(Fila *f, int v) {
    if (f->total == CAP) {
        return 0;
    }
    f->dados[(f->inicio + f->total) % CAP] = v;
    f->total++;
    return 1;
}

int sair(Fila *f, int *v) {
    if (f->total == 0) {
        return 0;
    }
    *v = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % CAP;
    f->total--;
    return 1;
}

int main(void) {
    Fila f = {{0}, 0, 0};
    int v;

    for (int i = 1; i <= 5; i++) {
        if (!entrar(&f, i)) {
            printf("cheia, %d recusado\n", i);
        }
    }
    sair(&f, &v);
    entrar(&f, 6);
    while (sair(&f, &v)) {
        printf("%d ", v);
    }
    printf("\n");
    return 0;
}
