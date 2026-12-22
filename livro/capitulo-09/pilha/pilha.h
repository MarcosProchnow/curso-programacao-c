#ifndef PILHA_H
#define PILHA_H

typedef struct Pilha Pilha;          /* tipo incompleto */

Pilha *pilha_criar(void);
int    pilha_empilhar(Pilha *p, int valor);
int    pilha_desempilhar(Pilha *p, int *valor);
void   pilha_destruir(Pilha *p);

#endif
