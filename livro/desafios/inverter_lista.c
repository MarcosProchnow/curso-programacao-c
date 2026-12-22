#include <stdio.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

void inverter(No **inicio) {
    No *pronta = NULL;
    No *atual = *inicio;
    while (atual != NULL) {
        No *prox = atual->prox;   /* antes de mudar */
        atual->prox = pronta;
        pronta = atual;
        atual = prox;
    }
    *inicio = pronta;
}

int main(void) {
    No c = {30, NULL}, b = {20, &c}, a = {10, &b};
    No *lista = &a;

    inverter(&lista);
    for (const No *p = lista; p != NULL; p = p->prox) {
        printf("%d ", p->valor);
    }
    printf("\n");
    return 0;
}
