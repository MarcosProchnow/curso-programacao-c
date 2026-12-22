#ifndef VETOR_H
#define VETOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *dados;
    size_t tamanho;    /* quantos valores estão em uso */
    size_t capacidade; /* quantos valores cabem no bloco */
} Vetor;

void vetor_iniciar(Vetor *v);

/* false se faltar memória: o vetor não muda. */
bool vetor_adicionar(Vetor *v, int valor);

/* As duas devolvem false se o índice não existir. */
bool vetor_obter(const Vetor *v, size_t indice, int *saida);
bool vetor_alterar(Vetor *v, size_t indice, int valor);

void vetor_liberar(Vetor *v);

#endif
