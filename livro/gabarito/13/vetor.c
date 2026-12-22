#include <stdint.h>
#include <stdlib.h>

#include "vetor.h"

void vetor_iniciar(Vetor *v) {
    v->dados = NULL;
    v->tamanho = 0;
    v->capacidade = 0;
}

bool vetor_adicionar(Vetor *v, int valor) {
    if (v->tamanho == v->capacidade) {
        /* a conta abaixo precisa caber em um size_t */
        if (v->capacidade > SIZE_MAX / 2 / sizeof *v->dados) {
            return false;
        }
        size_t nova =
            v->capacidade == 0 ? 4 : v->capacidade * 2;
        int *p = realloc(v->dados, nova * sizeof *p);
        if (p == NULL) {
            return false; /* o bloco antigo continua válido */
        }
        v->dados = p;
        v->capacidade = nova;
    }
    v->dados[v->tamanho] = valor;
    v->tamanho++;
    return true;
}

bool vetor_obter(const Vetor *v, size_t indice, int *saida) {
    if (indice >= v->tamanho) {
        return false;
    }
    *saida = v->dados[indice];
    return true;
}

bool vetor_alterar(Vetor *v, size_t indice, int valor) {
    if (indice >= v->tamanho) {
        return false;
    }
    v->dados[indice] = valor;
    return true;
}

/* Deixa o vetor vazio e pronto para ser usado de novo. */
void vetor_liberar(Vetor *v) {
    free(v->dados);
    vetor_iniciar(v);
}
