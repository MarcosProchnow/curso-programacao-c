#include <stdio.h>

#include "chamados.h"

int adicionar(Chamado lista[], int n, Chamado novo)
{
    if (n >= MAX_CHAMADOS)
    {
        return n;
    }
    lista[n] = novo;
    return n + 1;
}

int fechar(Chamado lista[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (lista[i].id == id)
        {
            lista[i].aberto = 0;
            return 1;
        }
    }
    return 0;
}

void listar(const Chamado lista[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("#%d %s [", lista[i].id, lista[i].titulo);
        if (lista[i].aberto)
        {
            printf("aberto");
        }
        else
        {
            printf("fechado");
        }
        printf("]\n");
    }
}
