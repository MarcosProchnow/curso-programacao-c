#include <stdio.h>

#define CAP 32

typedef struct {
    int v[CAP];
    int n;
} Heap;

void trocar(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int inserir(Heap *h, int x) {
    if (h->n == CAP) {
        return 0;
    }
    int i = h->n++;
    h->v[i] = x;
    while (i > 0 && h->v[(i - 1) / 2] < h->v[i]) {
        trocar(&h->v[(i - 1) / 2], &h->v[i]);
        i = (i - 1) / 2;
    }
    return 1;
}

int retirar(Heap *h, int *topo) {
    if (h->n == 0) {
        return 0;
    }
    *topo = h->v[0];
    h->v[0] = h->v[--h->n];
    int i = 0;
    for (;;) {
        int m = i, e = 2 * i + 1, d = e + 1;
        if (e < h->n && h->v[e] > h->v[m]) {
            m = e;
        }
        if (d < h->n && h->v[d] > h->v[m]) {
            m = d;
        }
        if (m == i) {
            break;
        }
        trocar(&h->v[i], &h->v[m]);
        i = m;
    }
    return 1;
}

int main(void) {
    Heap h = {{0}, 0};
    int entrada[] = {3, 9, 1, 7, 5};

    for (int i = 0; i < 5; i++) {
        if (!inserir(&h, entrada[i])) {
            printf("cheio, %d recusado\n", entrada[i]);
        }
    }
    int x = 0;
    while (retirar(&h, &x)) {
        printf("%d ", x);
    }
    printf("\n");
    return 0;
}
