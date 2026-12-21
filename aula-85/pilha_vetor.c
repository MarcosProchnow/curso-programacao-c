#include <stdlib.h>

#include "pilha.h"

struct Pilha
{
    int *dados;
    size_t tamanho;
    size_t capacidade;
};

Pilha *pilha_criar(void)
{
    Pilha *p = malloc(sizeof *p);
    if (p == NULL)
    {
        return NULL;
    }
    p->dados = NULL;
    p->tamanho = 0;
    p->capacidade = 0;
    return p;
}

void pilha_liberar(Pilha *p)
{
    if (p != NULL)
    {
        free(p->dados);
        free(p);
    }
}

bool pilha_empilhar(Pilha *p, int valor)
{
    if (p->tamanho == p->capacidade)
    {
        size_t nova = p->capacidade == 0 ? 4 : p->capacidade * 2;
        int *maior = realloc(p->dados, nova * sizeof *maior);
        if (maior == NULL)
        {
            return false;
        }
        p->dados = maior;
        p->capacidade = nova;
    }
    p->dados[p->tamanho++] = valor;
    return true;
}

bool pilha_desempilhar(Pilha *p, int *valor)
{
    if (p->tamanho == 0)
    {
        return false;
    }
    *valor = p->dados[--p->tamanho];
    return true;
}

bool pilha_topo(const Pilha *p, int *valor)
{
    if (p->tamanho == 0)
    {
        return false;
    }
    *valor = p->dados[p->tamanho - 1];
    return true;
}

bool pilha_vazia(const Pilha *p)
{
    return p->tamanho == 0;
}
