#include <stdio.h>
#include <stdlib.h>

int crescente(const void *a, const void *b) {
    const int *x = a, *y = b;
    return (*x > *y) - (*x < *y);
}

int main(void) {
    int v[] = {205, 101, 310, 150};
    int alvos[] = {205, 999};

    qsort(v, 4, sizeof v[0], crescente);
    for (int i = 0; i < 2; i++) {
        int *p = bsearch(&alvos[i], v, 4, sizeof v[0],
                         crescente);
        if (p == NULL) {
            printf("%d: não existe\n", alvos[i]);
        } else {
            printf("%d: posição %d\n", *p, (int)(p - v));
        }
    }
    return 0;
}
