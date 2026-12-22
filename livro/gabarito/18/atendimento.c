#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "atendimento.h"

/* Escolha da estrutura: fila circular em um vetor. Quem
 * chegou primeiro sai primeiro, a capacidade é conhecida e
 * entrar ou sair custa O(1), sem alocar nada. Uma lista
 * também serviria, com um malloc por cliente. */

struct Fila {
    Cliente *dados;
    size_t capacidade;
    size_t inicio; /* posição do primeiro da fila */
    size_t tamanho;
};

Fila *fila_criar(size_t capacidade) {
    if (capacidade == 0 ||
        capacidade > SIZE_MAX / sizeof(Cliente)) {
        return NULL;
    }
    Fila *f = malloc(sizeof *f);
    if (f == NULL) {
        return NULL;
    }
    f->dados = malloc(capacidade * sizeof *f->dados);
    if (f->dados == NULL) {
        free(f);
        return NULL;
    }
    f->capacidade = capacidade;
    f->inicio = 0;
    f->tamanho = 0;
    return f;
}

void fila_liberar(Fila *f) {
    if (f != NULL) {
        free(f->dados);
        free(f);
    }
}

bool fila_entrar(Fila *f, const Cliente *c) {
    if (f->tamanho == f->capacidade) {
        return false;
    }
    f->dados[(f->inicio + f->tamanho) % f->capacidade] = *c;
    f->tamanho++;
    return true;
}

bool fila_sair(Fila *f, Cliente *saida) {
    if (f->tamanho == 0) {
        return false;
    }
    *saida = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return true;
}

size_t fila_tamanho(const Fila *f) {
    return f->tamanho;
}

bool atendimento_relatorio(Fila *f, char *saida, size_t max) {
    size_t usado = 0; /* bytes já escritos em saida */
    int livre = 0;    /* minuto em que o guichê fica livre */
    int atendidos = 0;
    long espera_total = 0;
    Cliente c;

    while (fila_sair(f, &c)) {
        int inicio = c.chegada > livre ? c.chegada : livre;
        int espera = inicio - c.chegada;
        livre = inicio + c.duracao;
        int n = snprintf(saida + usado, max - usado,
                         "Senha %d %s: chegou %d, atendida "
                         "de %d a %d, esperou %d\n",
                         c.senha, c.nome, c.chegada, inicio,
                         livre, espera);
        if (n < 0 || (size_t)n >= max - usado) {
            return false;
        }
        usado += (size_t)n;
        atendidos++;
        espera_total += espera;
    }

    double media = 0.0;
    if (atendidos > 0) {
        media = (double)espera_total / atendidos;
    }
    int n = snprintf(saida + usado, max - usado,
                     "Atendidos: %d, espera media: %.1f\n",
                     atendidos, media);
    return n >= 0 && (size_t)n < max - usado;
}
