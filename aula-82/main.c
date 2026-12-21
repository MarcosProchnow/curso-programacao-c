#include <stdio.h>

#include "placar.h"

int main(void)
{
    Placar *p = placar_criar();
    if (p == NULL)
    {
        return 1;
    }
    placar_somar(p, 10);
    placar_somar(p, 25);
    placar_somar(p, 5);
    printf("jogadas: %zu, total: %d\n", placar_jogadas(p), placar_total(p));
    placar_liberar(p);
    return 0;
}
