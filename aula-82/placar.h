#ifndef PLACAR_H
#define PLACAR_H

#include <stddef.h>

typedef struct Placar Placar;

Placar *placar_criar(void);
void placar_somar(Placar *p, int pontos);
int placar_total(const Placar *p);
size_t placar_jogadas(const Placar *p);
void placar_liberar(Placar *p);

#endif
