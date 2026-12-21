#include <stdio.h>

#include "pilha.h"

int main(void)
{
    Pilha *p = pilha_criar();
    if (p == NULL)
    {
        return 1;
    }
    for (int i = 1; i <= 6; i++)
    {
        pilha_empilhar(p, i * 10);
    }
    int v;
    if (pilha_topo(p, &v))
    {
        printf("topo: %d\n", v);
    }
    while (pilha_desempilhar(p, &v))
    {
        printf("saiu %d\n", v);
    }
    printf("vazia: %s\n", pilha_vazia(p) ? "sim" : "nao");
    printf("desempilhar vazia: %s\n", pilha_desempilhar(p, &v) ? "sim" : "nao");
    pilha_liberar(p);
    return 0;
}
