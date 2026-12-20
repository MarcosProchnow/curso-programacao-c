#include <stdio.h>

#include "chamados.h"

int main(void)
{
    Chamado lista[MAX_CHAMADOS];
    int n = 0;

    Chamado a = {1, "Impressora parada", 1};
    Chamado b = {2, "Sem internet", 1};
    n = adicionar(lista, n, a);
    n = adicionar(lista, n, b);
    fechar(lista, n, 1);
    listar(lista, n);
    return 0;
}
