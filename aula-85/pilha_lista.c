#include <stdlib.h>

#include "pilha.h"

typedef struct No
{
    int valor;
    struct No *prox;
} No;

struct Pilha
{
    No *topo;
};

Pilha *pilha_criar(void)
{
    Pilha *p = malloc(sizeof *p);
    if (p == NULL)
    {
        return NULL;
    }
    p->topo = NULL;
    return p;
}

void pilha_liberar(Pilha *p)
{
    if (p == NULL)
    {
        return;
    }
    while (p->topo != NULL)
    {
        No *morto = p->topo;
        p->topo = morto->prox;
        free(morto);
    }
    free(p);
}

bool pilha_empilhar(Pilha *p, int valor)
{
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
    {
        return false;
    }
    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
    return true;
}

bool pilha_desempilhar(Pilha *p, int *valor)
{
    if (p->topo == NULL)
    {
        return false;
    }
    No *morto = p->topo;
    *valor = morto->valor;
    p->topo = morto->prox;
    free(morto);
    return true;
}

bool pilha_topo(const Pilha *p, int *valor)
{
    if (p->topo == NULL)
    {
        return false;
    }
    *valor = p->topo->valor;
    return true;
}

bool pilha_vazia(const Pilha *p)
{
    return p->topo == NULL;
}
