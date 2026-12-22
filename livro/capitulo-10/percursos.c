#include <stdio.h>

typedef struct No {
    int valor;
    const struct No *esq, *dir;
} No;

void pre(const No *r) {
    if (r == NULL) {
        return;
    }
    printf("%d ", r->valor);
    pre(r->esq);
    pre(r->dir);
}

void em_ordem(const No *r) {
    if (r == NULL) {
        return;
    }
    em_ordem(r->esq);
    printf("%d ", r->valor);
    em_ordem(r->dir);
}

void pos(const No *r) {
    if (r == NULL) {
        return;
    }
    pos(r->esq);
    pos(r->dir);
    printf("%d ", r->valor);
}

int main(void) {
    No n1 = {1, NULL, NULL}, n3 = {3, NULL, NULL};
    No n5 = {5, NULL, NULL}, n7 = {7, NULL, NULL};
    No n2 = {2, &n1, &n3}, n6 = {6, &n5, &n7};
    No raiz = {4, &n2, &n6};

    printf("pré-ordem: ");
    pre(&raiz);
    printf("\nem ordem:  ");
    em_ordem(&raiz);
    printf("\npós-ordem: ");
    pos(&raiz);
    printf("\n");
    return 0;
}
