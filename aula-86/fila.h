#ifndef FILA_H
#define FILA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Fila Fila;

Fila *fila_criar(size_t capacidade);
void fila_liberar(Fila *f);
bool fila_entrar(Fila *f, int valor);
bool fila_sair(Fila *f, int *valor);
size_t fila_tamanho(const Fila *f);
void fila_mostrar(const Fila *f);

#endif
