#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t usados = 0, capacidade = 2;
    int *v = malloc(capacidade * sizeof *v);
    if (v == NULL) {
        return 1;
    }
    for (int i = 1; i <= 7; i++) {
        if (usados == capacidade) {
            int *novo = realloc(v,
                                2 * capacidade * sizeof *v);
            if (novo == NULL) {
                free(v);
                return 1;
            }
            v = novo;
            capacidade *= 2;
            printf("capacidade agora: %zu\n", capacidade);
        }
        v[usados++] = i * 10;
    }
    printf("itens: %zu, último: %d\n", usados, v[usados - 1]);
    free(v);
    return 0;
}
