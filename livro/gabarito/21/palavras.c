#include "palavras.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Escolha da estrutura: tabela hash com encadeamento. Cada
 * palavra lida exige uma busca, que na média olha poucos
 * nós. Palavras do mesmo balde ficam em uma lista. A tabela
 * não tem ordem: o relatório ordena um vetor de ponteiros
 * com qsort. */
#define BALDES 512

typedef struct No {
    char palavra[PALAVRA_MAX];
    size_t contagem;
    struct No *prox;
} No;

struct Contador {
    No *baldes[BALDES];
    size_t total;
    size_t distintas;
};

static size_t balde_de(const char *palavra) {
    unsigned h = 5381;
    for (size_t i = 0; palavra[i] != '\0'; i++) {
        h = h * 33 + (unsigned char)palavra[i];
    }
    return h % BALDES;
}

Contador *contador_criar(void) {
    return calloc(1, sizeof(Contador));
}

void contador_liberar(Contador *c) {
    if (c == NULL) {
        return;
    }
    for (size_t i = 0; i < BALDES; i++) {
        No *p = c->baldes[i];
        while (p != NULL) {
            No *prox = p->prox;
            free(p);
            p = prox;
        }
    }
    free(c);
}

/* Bytes acima de 127 formam as letras acentuadas do UTF-8. */
static bool e_letra(unsigned char b) {
    return (b >= 'A' && b <= 'Z') || (b >= 'a' && b <= 'z') ||
           b > 127;
}

static No *achar(const Contador *c, const char *palavra) {
    No *p = c->baldes[balde_de(palavra)];
    while (p != NULL && strcmp(p->palavra, palavra) != 0) {
        p = p->prox;
    }
    return p;
}

/* Soma 1 à palavra. Se ela é nova, cria o nó. */
static bool contar(Contador *c, const char *palavra) {
    No *no = achar(c, palavra);
    if (no == NULL) {
        no = malloc(sizeof *no);
        if (no == NULL) {
            return false;
        }
        /* quem chama contar já conferiu o tamanho */
        strcpy(no->palavra, palavra);
        no->contagem = 0;
        size_t i = balde_de(palavra);
        no->prox = c->baldes[i];
        c->baldes[i] = no;
        c->distintas++;
    }
    no->contagem++;
    c->total++;
    return true;
}

bool contador_adicionar_texto(Contador *c,
                              const char *texto) {
    if (c == NULL || texto == NULL) {
        return false;
    }
    char palavra[PALAVRA_MAX];
    size_t n = 0; /* bytes da palavra atual */
    for (size_t i = 0;; i++) {
        unsigned char b = (unsigned char)texto[i];
        if (e_letra(b)) {
            if (b >= 'A' && b <= 'Z') {
                b = (unsigned char)(b - 'A' + 'a');
            }
            if (n < PALAVRA_MAX) {
                palavra[n] = (char)b;
            }
            n++;
            continue;
        }
        /* a palavra acabou: conta, se ela cabe no nó */
        if (n > 0 && n < PALAVRA_MAX) {
            palavra[n] = '\0';
            if (!contar(c, palavra)) {
                return false;
            }
        }
        n = 0;
        if (b == '\0') {
            return true;
        }
    }
}

size_t contador_total(const Contador *c) {
    return c->total;
}

size_t contador_distintas(const Contador *c) {
    return c->distintas;
}

size_t contador_de(const Contador *c, const char *palavra) {
    if (palavra == NULL) {
        return 0;
    }
    const No *no = achar(c, palavra);
    return no == NULL ? 0 : no->contagem;
}

/* O vetor guarda ponteiros: a e b apontam para ponteiros. */
static int comparar(const void *a, const void *b) {
    const No *x = *(const No *const *)a;
    const No *y = *(const No *const *)b;
    if (x->contagem != y->contagem) {
        return x->contagem > y->contagem ? -1 : 1;
    }
    return strcmp(x->palavra, y->palavra);
}

bool contador_relatorio(const Contador *c, size_t n,
                        char *saida, size_t max) {
    if (max == 0) {
        return false;
    }
    saida[0] = '\0';
    if (c->distintas == 0 || n == 0) {
        return true;
    }
    const No **nos = malloc(c->distintas * sizeof *nos);
    if (nos == NULL) {
        return false;
    }
    size_t k = 0;
    for (size_t i = 0; i < BALDES; i++) {
        for (const No *p = c->baldes[i]; p != NULL;
             p = p->prox) {
            nos[k++] = p;
        }
    }
    qsort(nos, k, sizeof *nos, comparar);
    size_t usado = 0;
    bool ok = true;
    for (size_t i = 0; i < k && i < n && ok; i++) {
        int escrito =
            snprintf(saida + usado, max - usado, "%s: %zu\n",
                     nos[i]->palavra, nos[i]->contagem);
        if (escrito < 0 || (size_t)escrito >= max - usado) {
            ok = false;
        } else {
            usado += (size_t)escrito;
        }
    }
    free(nos);
    return ok;
}
