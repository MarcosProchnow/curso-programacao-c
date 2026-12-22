#include "pastas.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Escolha da estrutura: árvore com "primeiro filho" e
 * "próximo irmão". Os filhos de uma pasta formam uma lista,
 * sem limite de quantidade. O ponteiro para o pai permite
 * montar o caminho de baixo para cima. */

struct Pasta {
    char nome[NOME_MAX];
    long bytes;
    Pasta *pai;   /* NULL na raiz */
    Pasta *filho; /* o primeiro filho */
    Pasta *irmao; /* o próximo filho do mesmo pai */
};

static bool nome_valido(const char *nome, long bytes) {
    return nome != NULL && bytes >= 0 && nome[0] != '\0' &&
           strlen(nome) < NOME_MAX &&
           strchr(nome, '/') == NULL;
}

Pasta *pasta_criar(const char *nome, long bytes) {
    if (!nome_valido(nome, bytes)) {
        return NULL;
    }
    Pasta *p = calloc(1, sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    strcpy(p->nome, nome);
    p->bytes = bytes;
    return p;
}

void pasta_liberar(Pasta *p) {
    if (p == NULL) {
        return;
    }
    Pasta *f = p->filho;
    while (f != NULL) {
        Pasta *prox = f->irmao; /* antes de liberar f */
        pasta_liberar(f);
        f = prox;
    }
    free(p);
}

/* tamanho diz quantos bytes de nome comparar: no meio de
 * um caminho, o nome termina em uma barra, e não em '\0'. */
static Pasta *filho_chamado(const Pasta *pai,
                            const char *nome,
                            size_t tamanho) {
    for (Pasta *f = pai->filho; f != NULL; f = f->irmao) {
        if (strlen(f->nome) == tamanho &&
            strncmp(f->nome, nome, tamanho) == 0) {
            return f;
        }
    }
    return NULL;
}

Pasta *pasta_adicionar(Pasta *pai, const char *nome,
                       long bytes) {
    if (pai == NULL || nome == NULL ||
        filho_chamado(pai, nome, strlen(nome)) != NULL) {
        return NULL;
    }
    Pasta *novo = pasta_criar(nome, bytes);
    if (novo == NULL) {
        return NULL;
    }
    novo->pai = pai;
    Pasta **fim = &pai->filho;
    while (*fim != NULL) {
        fim = &(*fim)->irmao;
    }
    *fim = novo;
    return novo;
}

Pasta *pasta_achar(Pasta *raiz, const char *caminho) {
    if (raiz == NULL || caminho == NULL) {
        return NULL;
    }
    /* o primeiro nome do caminho é o da própria raiz */
    size_t n = strcspn(caminho, "/");
    if (strlen(raiz->nome) != n ||
        strncmp(raiz->nome, caminho, n) != 0) {
        return NULL;
    }
    Pasta *atual = raiz;
    while (atual != NULL && caminho[n] == '/') {
        caminho += n + 1; /* começo do próximo nome */
        n = strcspn(caminho, "/");
        atual = filho_chamado(atual, caminho, n);
    }
    return atual;
}

/* Escreve primeiro o caminho do pai e depois o nome de p.
 * *usado é a quantidade de bytes já escritos em saida. */
static bool escrever_caminho(const Pasta *p, char *saida,
                             size_t max, size_t *usado) {
    if (p->pai != NULL &&
        !escrever_caminho(p->pai, saida, max, usado)) {
        return false;
    }
    int n = snprintf(saida + *usado, max - *usado, "%s%s",
                     p->pai != NULL ? "/" : "", p->nome);
    if (n < 0 || (size_t)n >= max - *usado) {
        return false;
    }
    *usado += (size_t)n;
    return true;
}

bool pasta_caminho(const Pasta *p, char *saida, size_t max) {
    if (p == NULL || max == 0) {
        return false;
    }
    size_t usado = 0;
    saida[0] = '\0';
    return escrever_caminho(p, saida, max, &usado);
}

long pasta_total(const Pasta *p) {
    if (p == NULL) {
        return 0;
    }
    long soma = p->bytes;
    for (const Pasta *f = p->filho; f != NULL; f = f->irmao) {
        soma += pasta_total(f);
    }
    return soma;
}

/* Uma linha para p e depois as dos filhos, mais recuadas. */
static bool escrever_arvore(const Pasta *p, int nivel,
                            char *saida, size_t max,
                            size_t *usado) {
    int n =
        snprintf(saida + *usado, max - *usado, "%*s%s: %ld\n",
                 nivel * 2, "", p->nome, pasta_total(p));
    if (n < 0 || (size_t)n >= max - *usado) {
        return false;
    }
    *usado += (size_t)n;
    for (const Pasta *f = p->filho; f != NULL; f = f->irmao) {
        if (!escrever_arvore(f, nivel + 1, saida, max,
                             usado)) {
            return false;
        }
    }
    return true;
}

bool pasta_relatorio(const Pasta *raiz, char *saida,
                     size_t max) {
    if (raiz == NULL || max == 0) {
        return false;
    }
    size_t usado = 0;
    saida[0] = '\0';
    return escrever_arvore(raiz, 0, saida, max, &usado);
}

bool pasta_remover(Pasta *pai, const char *nome) {
    if (pai == NULL || nome == NULL) {
        return false;
    }
    /* p aponta para o ponteiro que leva ao nó procurado */
    Pasta **p = &pai->filho;
    while (*p != NULL && strcmp((*p)->nome, nome) != 0) {
        p = &(*p)->irmao;
    }
    if (*p == NULL) {
        return false;
    }
    Pasta *removida = *p;
    *p = removida->irmao;
    pasta_liberar(removida);
    return true;
}
