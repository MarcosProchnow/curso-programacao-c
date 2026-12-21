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
    return 0;
}
