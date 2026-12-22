#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq, *dir;
} No;

int inserir(No **r, int valor) {
    while (*r != NULL) {
        r = valor < (*r)->valor ? &(*r)->esq : &(*r)->dir;
    }
    *r = calloc(1, sizeof **r);
    if (*r == NULL) {
        return 0;
    }
    (*r)->valor = valor;
    return 1;
}

void em_ordem(const No *r) {
    if (r == NULL) {
        return;
    }
    em_ordem(r->esq);
    printf("%d ", r->valor);
    em_ordem(r->dir);
}

int altura(const No *r) {
    if (r == NULL) {
        return 0;
    }
    int e = altura(r->esq), d = altura(r->dir);
    return 1 + (e > d ? e : d);
}

void liberar(No *r) {
    if (r == NULL) {
        return;
    }
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    int balanceada[] = {4, 2, 6, 1, 3, 5, 7};
    No *a = NULL, *b = NULL;

    for (int i = 0; i < 7; i++) {
        if (!inserir(&a, balanceada[i])
            || !inserir(&b, i + 1)) {
            liberar(a);
            liberar(b);
            return 1;
        }
    }
    em_ordem(a);
    printf("\naltura com ordem misturada: %d\n", altura(a));
    printf("altura com ordem crescente: %d\n", altura(b));
    liberar(a);
    liberar(b);
    return 0;
}
