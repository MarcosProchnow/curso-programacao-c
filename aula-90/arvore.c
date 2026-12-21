#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criar(int valor, No *esq, No *dir)
{
    No *n = malloc(sizeof *n);
    if (n == NULL)
    {
        return NULL;
    }
    n->valor = valor;
    n->esq = esq;
    n->dir = dir;
    return n;
}

void pre_ordem(const No *r)
{
    if (r == NULL)
    {
        return;
    }
    printf("%d ", r->valor);
    pre_ordem(r->esq);
    pre_ordem(r->dir);
}

void em_ordem(const No *r)
{
    if (r == NULL)
    {
        return;
    }
    em_ordem(r->esq);
    printf("%d ", r->valor);
    em_ordem(r->dir);
}

void pos_ordem(const No *r)
{
    if (r == NULL)
    {
        return;
    }
    pos_ordem(r->esq);
    pos_ordem(r->dir);
    printf("%d ", r->valor);
}

int altura(const No *r)
{
    if (r == NULL)
    {
        return 0;
    }
    int e = altura(r->esq);
    int d = altura(r->dir);
    return 1 + (e > d ? e : d);
}

int contar(const No *r)
{
    if (r == NULL)
    {
        return 0;
    }
    return 1 + contar(r->esq) + contar(r->dir);
}

void liberar(No *r)
{
    if (r == NULL)
    {
        return;
    }
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void)
{
    No *raiz = criar(1,
                     criar(2, criar(4, NULL, NULL), criar(5, NULL, NULL)),
                     criar(3, criar(6, NULL, NULL), NULL));
    if (raiz == NULL)
    {
        return 1;
    }
    printf("pre ordem: ");
    pre_ordem(raiz);
    printf("\n");
    printf("em ordem:  ");
    em_ordem(raiz);
    printf("\n");
    printf("pos ordem: ");
    pos_ordem(raiz);
    printf("\n");
    printf("altura: %d, nos: %d\n", altura(raiz), contar(raiz));
    liberar(raiz);
    return 0;
}
