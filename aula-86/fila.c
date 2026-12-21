#include <stdio.h>
#include <stdlib.h>

#include "fila.h"

struct Fila
{
    int *dados;
    size_t capacidade;
    size_t inicio;
    size_t tamanho;
};

Fila *fila_criar(size_t capacidade)
{
    if (capacidade == 0)
    {
        return NULL;
    }
    Fila *f = malloc(sizeof *f);
    if (f == NULL)
    {
        return NULL;
    }
    f->dados = malloc(capacidade * sizeof *f->dados);
    if (f->dados == NULL)
    {
        free(f);
        return NULL;
    }
    f->capacidade = capacidade;
    f->inicio = 0;
    f->tamanho = 0;
    return f;
}

void fila_liberar(Fila *f)
{
    if (f != NULL)
    {
        free(f->dados);
        free(f);
    }
}

bool fila_entrar(Fila *f, int valor)
{
    if (f->tamanho == f->capacidade)
    {
        return false;
    }
    size_t fim = (f->inicio + f->tamanho) % f->capacidade;
    f->dados[fim] = valor;
    f->tamanho++;
    return true;
}

bool fila_sair(Fila *f, int *valor)
{
    if (f->tamanho == 0)
    {
        return false;
    }
    *valor = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return true;
}

size_t fila_tamanho(const Fila *f)
{
    return f->tamanho;
}

void fila_mostrar(const Fila *f)
{
    printf("inicio=%zu tamanho=%zu:", f->inicio, f->tamanho);
    for (size_t i = 0; i < f->tamanho; i++)
    {
        printf(" %d", f->dados[(f->inicio + i) % f->capacidade]);
    }
    printf("\n");
}
