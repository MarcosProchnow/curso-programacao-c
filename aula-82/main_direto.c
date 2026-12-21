#include <stdio.h>

#include "placar.h"

int main(void)
{
    Placar *p = placar_criar();
    p->total = 999;
    printf("%d\n", placar_total(p));
    placar_liberar(p);
    return 0;
}
