#include <stdio.h>
#include <string.h>

#include "agenda.h"

int adicionar(Contato lista[], int n, Contato novo)
{
    (void)lista;
    (void)novo;
    return n;
}

int buscar(const Contato lista[], int n, const char nome[])
{
    (void)lista;
    (void)n;
    (void)nome;
    return -1;
}

int salvar(const char caminho[], const Contato lista[], int n)
{
    (void)caminho;
    (void)lista;
    (void)n;
    return 0;
}

int carregar(const char caminho[], Contato lista[], int max)
{
    (void)caminho;
    (void)lista;
    (void)max;
    return 0;
}
