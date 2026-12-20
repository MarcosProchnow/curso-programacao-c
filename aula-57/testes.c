#include <assert.h>
#include <stdio.h>

#include "chamados.h"

int main(void)
{
    Chamado lista[MAX_CHAMADOS];
    int n = 0;

    Chamado a = {1, "Impressora parada", 1};
    n = adicionar(lista, n, a);
    assert(n == 1);
    assert(fechar(lista, n, 1) == 1);
    assert(lista[0].aberto == 0);
    assert(fechar(lista, n, 9) == 0);

    printf("ok\n");
    return 0;
}
