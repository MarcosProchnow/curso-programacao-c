#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criar_no(int valor)
{
    No *n = calloc(1, sizeof *n);
    if (n != NULL)
    {
        n->valor = valor;
    }
    return n;
}

int inserir(No **raiz, int valor)
{
    if (*raiz == NULL)
    {
        *raiz = criar_no(valor);
        return *raiz != NULL;
    }
    if (valor < (*raiz)->valor)
    {
        return inserir(&(*raiz)->esq, valor);
    }
    if (valor > (*raiz)->valor)
    {
        return inserir(&(*raiz)->dir, valor);
    }
    return 0;
}

const No *buscar(const No *raiz, int valor, int *passos)
{
    *passos = 0;
    while (raiz != NULL)
    {
        (*passos)++;
        if (valor == raiz->valor)
        {
            return raiz;
        }
        raiz = valor < raiz->valor ? raiz->esq : raiz->dir;
    }
    return NULL;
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

int remover(No **raiz, int valor)
{
    if (*raiz == NULL)
    {
        return 0;
    }
    if (valor < (*raiz)->valor)
    {
        return remover(&(*raiz)->esq, valor);
    }
    if (valor > (*raiz)->valor)
    {
        return remover(&(*raiz)->dir, valor);
    }
    No *no = *raiz;
    if (no->esq == NULL)
    {
        *raiz = no->dir;
    }
    else if (no->dir == NULL)
    {
        *raiz = no->esq;
    }
    else
    {
        No *sucessor = no->dir;
        while (sucessor->esq != NULL)
        {
            sucessor = sucessor->esq;
        }
        no->valor = sucessor->valor;
        return remover(&no->dir, sucessor->valor);
    }
    free(no);
    return 1;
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
    int valores[] = {50, 30, 70, 20, 40, 60, 80, 40};
    No *raiz = NULL;
    for (size_t i = 0; i < sizeof valores / sizeof valores[0]; i++)
    {
        if (!inserir(&raiz, valores[i]))
        {
            printf("nao inseriu %d\n", valores[i]);
        }
    }
    printf("em ordem: ");
    em_ordem(raiz);
    printf("\n");
    int passos;
    const int procurados[] = {60, 65};
    for (size_t i = 0; i < 2; i++)
    {
        const No *achado = buscar(raiz, procurados[i], &passos);
        printf("buscar %d: %s em %d passos\n", procurados[i], achado != NULL ? "achou" : "nao existe", passos);
    }
    printf("remove 20: %d\n", remover(&raiz, 20));
    em_ordem(raiz);
    printf("\n");
    printf("remove 30: %d\n", remover(&raiz, 30));
    em_ordem(raiz);
    printf("\n");
    printf("remove 50: %d\n", remover(&raiz, 50));
    em_ordem(raiz);
    printf("\n");
    printf("remove 99: %d\n", remover(&raiz, 99));
    liberar(raiz);
    return 0;
}
