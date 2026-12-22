#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *nome;
    int pontos;
} Jogador;

int por_pontos(const void *a, const void *b) {
    const Jogador *x = a, *y = b;
    if (x->pontos != y->pontos) {
        return (x->pontos < y->pontos)
             - (x->pontos > y->pontos);
    }
    return strcmp(x->nome, y->nome);
}

int main(void) {
    Jogador v[] = {{"Caio", 70}, {"Bia", 90}, {"Ana", 70}};

    qsort(v, 3, sizeof v[0], por_pontos);
    for (int i = 0; i < 3; i++) {
        printf("%s %d\n", v[i].nome, v[i].pontos);
    }
    return 0;
}
