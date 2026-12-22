#include "triagem.h"

#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Escolha da estrutura: heap de mínimo em um vetor. O mais
 * urgente fica na posição 0, e entrar e sair custam
 * O(log n). O heap não guarda a ordem entre iguais: por
 * isso cada chamado leva um número de ordem de entrada. */

typedef struct {
    Chamado chamado;
    unsigned long ordem;
} Item;

struct Triagem {
    Item *itens;
    size_t capacidade;
    size_t tamanho;
    unsigned long proxima_ordem;
};

/* A regra toda: prioridade e, no empate, ordem de entrada. */
static bool vem_antes(const Item *a, const Item *b) {
    if (a->chamado.prioridade != b->chamado.prioridade) {
        return a->chamado.prioridade < b->chamado.prioridade;
    }
    return a->ordem < b->ordem;
}

static void trocar(Item *a, Item *b) {
    Item t = *a;
    *a = *b;
    *b = t;
}

/* O item i sobe enquanto vier antes do pai. */
static void subir(Triagem *t, size_t i) {
    while (i > 0) {
        size_t pai = (i - 1) / 2;
        if (!vem_antes(&t->itens[i], &t->itens[pai])) {
            break;
        }
        trocar(&t->itens[i], &t->itens[pai]);
        i = pai;
    }
}

/* O item i desce enquanto um dos filhos vier antes dele. */
static void descer(Triagem *t, size_t i) {
    for (;;) {
        size_t esq = 2 * i + 1;
        size_t dir = 2 * i + 2;
        size_t primeiro = i;
        if (esq < t->tamanho &&
            vem_antes(&t->itens[esq], &t->itens[primeiro])) {
            primeiro = esq;
        }
        if (dir < t->tamanho &&
            vem_antes(&t->itens[dir], &t->itens[primeiro])) {
            primeiro = dir;
        }
        if (primeiro == i) {
            break;
        }
        trocar(&t->itens[i], &t->itens[primeiro]);
        i = primeiro;
    }
}

Triagem *triagem_criar(size_t capacidade) {
    if (capacidade == 0 ||
        capacidade > SIZE_MAX / sizeof(Item)) {
        return NULL;
    }
    Triagem *t = calloc(1, sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->itens = malloc(capacidade * sizeof *t->itens);
    if (t->itens == NULL) {
        free(t);
        return NULL;
    }
    t->capacidade = capacidade;
    return t;
}

void triagem_liberar(Triagem *t) {
    if (t != NULL) {
        free(t->itens);
        free(t);
    }
}

/* memchr confirma o '\0' antes de strpbrk ler o texto. */
static bool titulo_valido(const char *titulo) {
    const char *fim = memchr(titulo, '\0', TITULO_MAX);
    return fim != NULL && titulo[0] != '\0' &&
           strpbrk(titulo, ";\n") == NULL;
}

bool triagem_entrar(Triagem *t, const Chamado *c) {
    if (t->tamanho == t->capacidade || c->prioridade < 1 ||
        c->prioridade > PRIORIDADE_MAX ||
        !titulo_valido(c->titulo)) {
        return false;
    }
    t->itens[t->tamanho].chamado = *c;
    t->itens[t->tamanho].ordem = t->proxima_ordem++;
    subir(t, t->tamanho);
    t->tamanho++;
    return true;
}

bool triagem_ver(const Triagem *t, Chamado *saida) {
    if (t->tamanho == 0) {
        return false;
    }
    *saida = t->itens[0].chamado;
    return true;
}

bool triagem_proximo(Triagem *t, Chamado *saida) {
    if (t->tamanho == 0) {
        return false;
    }
    *saida = t->itens[0].chamado;
    t->tamanho--;
    t->itens[0] = t->itens[t->tamanho]; /* o último item */
    descer(t, 0);
    return true;
}

size_t triagem_tamanho(const Triagem *t) {
    return t->tamanho;
}

bool triagem_salvar(const Triagem *t, const char *caminho) {
    /* esvazia uma cópia, para a triagem original não mudar */
    Triagem *copia = triagem_criar(t->capacidade);
    if (copia == NULL) {
        return false;
    }
    memcpy(copia->itens, t->itens,
           t->tamanho * sizeof *t->itens);
    copia->tamanho = t->tamanho;

    FILE *arq = fopen(caminho, "w");
    if (arq == NULL) {
        triagem_liberar(copia);
        return false;
    }
    bool ok = true;
    Chamado c;
    while (ok && triagem_proximo(copia, &c)) {
        ok = fprintf(arq, "%d;%d;%s\n", c.numero,
                     c.prioridade, c.titulo) > 0;
    }
    if (fclose(arq) != 0) {
        ok = false;
    }
    triagem_liberar(copia);
    return ok;
}

/* Separa numero;prioridade;titulo. O conteúdo do título é
 * conferido depois, por triagem_entrar. */
static bool ler_chamado(char *linha, Chamado *c) {
    linha[strcspn(linha, "\n")] = '\0';
    char *fim;
    errno = 0;
    long numero = strtol(linha, &fim, 10);
    if (fim == linha || *fim != ';' || errno == ERANGE ||
        numero < INT_MIN || numero > INT_MAX) {
        return false;
    }
    const char *texto = fim + 1;
    long prioridade = strtol(texto, &fim, 10);
    if (fim == texto || *fim != ';' || prioridade < 1 ||
        prioridade > PRIORIDADE_MAX) {
        return false;
    }
    const char *titulo = fim + 1;
    if (strlen(titulo) >= TITULO_MAX) {
        return false;
    }
    c->numero = (int)numero;
    c->prioridade = (int)prioridade;
    strcpy(c->titulo, titulo);
    return true;
}

Triagem *triagem_carregar(const char *caminho,
                          size_t capacidade) {
    FILE *arq = fopen(caminho, "r");
    if (arq == NULL) {
        return NULL;
    }
    Triagem *t = triagem_criar(capacidade);
    bool ok = t != NULL;
    char linha[256];
    while (ok && fgets(linha, sizeof linha, arq) != NULL) {
        Chamado c;
        bool inteira =
            strchr(linha, '\n') != NULL || feof(arq);
        ok = inteira && ler_chamado(linha, &c) &&
             triagem_entrar(t, &c);
    }
    if (ferror(arq)) {
        ok = false;
    }
    fclose(arq);
    if (!ok) {
        triagem_liberar(t);
        return NULL;
    }
    return t;
}
