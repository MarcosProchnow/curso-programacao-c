#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

int inserir_inicio(No **inicio, int valor) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0;
    }
    novo->valor = valor;
    novo->prox = *inicio;
    *inicio = novo;
    return 1;
}

int inserir_em_ordem(No **inicio, int valor) {
    while (*inicio != NULL && (*inicio)->valor <= valor) {
        inicio = &(*inicio)->prox;
    }
    return inserir_inicio(inicio, valor);
}

void liberar(No *p) {
    while (p != NULL) {
        No *prox = p->prox;
        free(p);
        p = prox;
    }
}

int main(void) {
    int v[] = {30, 10, 20};
    No *lista = NULL;

    for (int i = 0; i < 3; i++) {
        if (!inserir_em_ordem(&lista, v[i])) {
            liberar(lista);
            return 1;
        }
    }
    for (No *p = lista; p != NULL; p = p->prox) {
        printf("%d ", p->valor);
    }
    printf("\n");
    liberar(lista);
    return 0;
}
