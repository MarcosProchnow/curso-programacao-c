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

const No *buscar(const No *r, int valor) {
    while (r != NULL && r->valor != valor) {
        r = valor < r->valor ? r->esq : r->dir;
    }
    return r;
}

int remover(No **r, int valor) {
    while (*r != NULL && (*r)->valor != valor) {
        r = valor < (*r)->valor ? &(*r)->esq : &(*r)->dir;
    }
    if (*r == NULL) {
        return 0;
    }
    No *alvo = *r;
    if (alvo->esq != NULL && alvo->dir != NULL) {
        r = &alvo->dir;
        while ((*r)->esq != NULL) {
            r = &(*r)->esq;
        }
        alvo->valor = (*r)->valor;
        alvo = *r;
    }
    *r = alvo->esq != NULL ? alvo->esq : alvo->dir;
    free(alvo);
    return 1;
}

void pre(const No *r) {
    if (r == NULL) {
        return;
    }
    printf("%d ", r->valor);
    pre(r->esq);
    pre(r->dir);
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
    int valores[] = {4, 2, 6, 1, 3, 5, 7};
    int saem[] = {1, 2, 4, 9};
    No *raiz = NULL;

    for (int i = 0; i < 7; i++) {
        if (!inserir(&raiz, valores[i])) {
            liberar(raiz);
            return 1;
        }
    }
    printf("início:   ");
    pre(raiz);
    printf("\n");
    for (int i = 0; i < 4; i++) {
        if (remover(&raiz, saem[i])) {
            printf("sem o %d:  ", saem[i]);
            pre(raiz);
            printf("\n");
        } else {
            printf("%d não está na árvore\n", saem[i]);
        }
    }
    printf("5: %s\n", buscar(raiz, 5) ? "achou" : "não há");
    printf("4: %s\n", buscar(raiz, 4) ? "achou" : "não há");
    liberar(raiz);
    return 0;
}
