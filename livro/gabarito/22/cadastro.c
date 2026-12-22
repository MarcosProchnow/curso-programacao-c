#include "cadastro.h"

#include <stdlib.h>

/* Escolha da estrutura: tabela hash com encadeamento. O
 * cadastro é consultado pelo número, e a busca olha só a
 * lista de um balde. A quantidade de baldes é fixa: com
 * muitos milhares de chamados, valeria redimensionar. */
#define BALDES 256

typedef struct No {
    Chamado chamado;
    struct No *prox;
} No;

struct Cadastro {
    No *baldes[BALDES];
    size_t total;
};

/* A multiplicação espalha números próximos ou múltiplos. */
static size_t balde_de(int numero) {
    unsigned int h = (unsigned int)numero * 2654435761u;
    return (h >> 16) % BALDES;
}

Cadastro *cadastro_criar(void) {
    return calloc(1, sizeof(Cadastro));
}

void cadastro_liberar(Cadastro *cad) {
    if (cad == NULL) {
        return;
    }
    for (size_t i = 0; i < BALDES; i++) {
        No *no = cad->baldes[i];
        while (no != NULL) {
            No *prox = no->prox; /* antes do free */
            free(no);
            no = prox;
        }
    }
    free(cad);
}

bool cadastro_inserir(Cadastro *cad, const Chamado *c) {
    if (cad == NULL || !chamado_valido(c) ||
        cadastro_buscar(cad, c->numero) != NULL) {
        return false;
    }
    No *no = malloc(sizeof(No));
    if (no == NULL) {
        return false;
    }
    no->chamado = *c;
    size_t b = balde_de(c->numero);
    no->prox = cad->baldes[b]; /* entra no começo */
    cad->baldes[b] = no;
    cad->total++;
    return true;
}

const Chamado *cadastro_buscar(const Cadastro *cad,
                               int numero) {
    if (cad == NULL) {
        return NULL;
    }
    for (const No *no = cad->baldes[balde_de(numero)];
         no != NULL; no = no->prox) {
        if (no->chamado.numero == numero) {
            return &no->chamado;
        }
    }
    return NULL;
}

bool cadastro_remover(Cadastro *cad, int numero) {
    if (cad == NULL) {
        return false;
    }
    /* ligacao aponta para o ponteiro que leva ao nó atual */
    No **ligacao = &cad->baldes[balde_de(numero)];
    while (*ligacao != NULL) {
        if ((*ligacao)->chamado.numero == numero) {
            No *removido = *ligacao;
            *ligacao = removido->prox;
            free(removido);
            cad->total--;
            return true;
        }
        ligacao = &(*ligacao)->prox;
    }
    return false;
}

size_t cadastro_tamanho(const Cadastro *cad) {
    return cad == NULL ? 0 : cad->total;
}

void cadastro_percorrer(const Cadastro *cad,
                        void (*visita)(const Chamado *c,
                                       void *contexto),
                        void *contexto) {
    if (cad == NULL || visita == NULL) {
        return;
    }
    for (size_t i = 0; i < BALDES; i++) {
        for (const No *no = cad->baldes[i]; no != NULL;
             no = no->prox) {
            visita(&no->chamado, contexto);
        }
    }
}
