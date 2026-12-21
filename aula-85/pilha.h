#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>

typedef struct Pilha Pilha;

Pilha *pilha_criar(void);
void pilha_liberar(Pilha *p);
bool pilha_empilhar(Pilha *p, int valor);
bool pilha_desempilhar(Pilha *p, int *valor);
bool pilha_topo(const Pilha *p, int *valor);
bool pilha_vazia(const Pilha *p);

#endif
