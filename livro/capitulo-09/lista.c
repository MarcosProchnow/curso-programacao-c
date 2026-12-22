#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

int inserir_fim(No **inicio, int valor) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0;
    }
    novo->valor = valor;
    novo->prox = NULL;
    while (*inicio != NULL) {
        inicio = &(*inicio)->prox;
    }
    *inicio = novo;
    return 1;
}

int remover(No **inicio, int valor) {
    while (*inicio != NULL) {
        No *atual = *inicio;
        if (atual->valor == valor) {
            *inicio = atual->prox;
            free(atual);
            return 1;
        }
        inicio = &atual->prox;
    }
    return 0;
}

void mostrar(const No *p) {
    for (; p != NULL; p = p->prox) {
        printf("%d ", p->valor);
    }
    printf("\n");
}

void liberar(No *p) {
    while (p != NULL) {
        No *prox = p->prox;
        free(p);
        p = prox;
    }
}

int main(void) {
    No *lista = NULL;
    for (int i = 1; i <= 5; i++) {
        if (!inserir_fim(&lista, i * 10)) {
            liberar(lista);
            return 1;
        }
    }
    mostrar(lista);
    remover(&lista, 10);
    remover(&lista, 30);
    remover(&lista, 50);
    mostrar(lista);
    liberar(lista);
    return 0;
}
