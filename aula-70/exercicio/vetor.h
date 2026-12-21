#ifndef VETOR_H
#define VETOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *dados;
    size_t tamanho;
    size_t capacidade;
} Vetor;

void vetor_iniciar(Vetor *v);
bool vetor_adicionar(Vetor *v, int valor);
bool vetor_obter(const Vetor *v, size_t indice, int *saida);
bool vetor_alterar(Vetor *v, size_t indice, int valor);
void vetor_liberar(Vetor *v);

#endif
