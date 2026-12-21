#include <stdlib.h>

#include "placar.h"

struct Placar
{
    int total;
    size_t jogadas;
};

Placar *placar_criar(void)
{
    return calloc(1, sizeof(Placar));
}

void placar_somar(Placar *p, int pontos)
{
    p->total += pontos;
    p->jogadas++;
}

int placar_total(const Placar *p)
{
    return p->total;
}

size_t placar_jogadas(const Placar *p)
{
    return p->jogadas;
}

void placar_liberar(Placar *p)
{
    free(p);
}
