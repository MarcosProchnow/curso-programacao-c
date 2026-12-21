#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int valor;
    struct No *prox;
} No;

No *criar_no(int valor)
{
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
    {
        return NULL;
    }
    novo->valor = valor;
    novo->prox = NULL;
    return novo;
}

int inserir_inicio(No **cabeca, int valor)
{
    No *novo = criar_no(valor);
    if (novo == NULL)
    {
        return 0;
    }
    novo->prox = *cabeca;
    *cabeca = novo;
    return 1;
}

int inserir_fim(No **cabeca, int valor)
{
    No *novo = criar_no(valor);
    if (novo == NULL)
    {
        return 0;
    }
    if (*cabeca == NULL)
    {
        *cabeca = novo;
        return 1;
    }
    No *atual = *cabeca;
    while (atual->prox != NULL)
    {
        atual = atual->prox;
    }
    atual->prox = novo;
    return 1;
}

void imprimir(const No *cabeca)
{
    for (const No *p = cabeca; p != NULL; p = p->prox)
    {
        printf("%d -> ", p->valor);
    }
    printf("NULL\n");
}

void liberar(No **cabeca)
{
    No *atual = *cabeca;
    while (atual != NULL)
    {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    *cabeca = NULL;
}

int remover(No **cabeca, int valor)
{
    No *atual = *cabeca;
    No *anterior = NULL;
    while (atual != NULL && atual->valor != valor)
    {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL)
    {
        return 0;
    }
    if (anterior == NULL)
    {
        *cabeca = atual->prox;
    }
    else
    {
        anterior->prox = atual->prox;
    }
    free(atual);
    return 1;
}

int main(void)
{
    No *lista = NULL;
    inserir_inicio(&lista, 30);
    inserir_inicio(&lista, 20);
    inserir_inicio(&lista, 10);
    imprimir(lista);
    inserir_fim(&lista, 40);
    inserir_fim(&lista, 50);
    imprimir(lista);
    printf("remove 10: %d\n", remover(&lista, 10));
    imprimir(lista);
    printf("remove 50: %d\n", remover(&lista, 50));
    imprimir(lista);
    printf("remove 30: %d\n", remover(&lista, 30));
    imprimir(lista);
    printf("remove 99: %d\n", remover(&lista, 99));
    liberar(&lista);
    return 0;
}
