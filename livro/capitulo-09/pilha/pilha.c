#include <stdlib.h>
#include "pilha.h"

struct Pilha {
    int *dados;
    size_t usados, capacidade;
};

Pilha *pilha_criar(void) {
    Pilha *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->usados = 0;
    p->capacidade = 2;
    p->dados = malloc(p->capacidade * sizeof *p->dados);
    if (p->dados == NULL) {
        free(p);
        return NULL;
    }
    return p;
}

int pilha_empilhar(Pilha *p, int valor) {
    if (p->usados == p->capacidade) {
        size_t nova = 2 * p->capacidade;
        int *maior = realloc(p->dados,
                             nova * sizeof *maior);
        if (maior == NULL) {
            return 0;
        }
        p->dados = maior;
        p->capacidade = nova;
    }
    p->dados[p->usados++] = valor;
    return 1;
}

int pilha_desempilhar(Pilha *p, int *valor) {
    if (p->usados == 0) {
        return 0;
    }
    *valor = p->dados[--p->usados];
    return 1;
}

void pilha_destruir(Pilha *p) {
    if (p != NULL) {
        free(p->dados);
        free(p);
    }
}
