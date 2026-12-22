#include <stdlib.h>
#include <string.h>

#include "editor.h"

/* Escolha da estrutura: duas pilhas de trechos. O último
 * trecho escrito é o primeiro a ser desfeito, e o último
 * desfeito é o primeiro a ser refeito. */

typedef struct {
    char **itens;
    size_t tamanho;
    size_t capacidade;
} Pilha;

struct Editor {
    char *texto;
    Pilha desfazer;
    Pilha refazer;
};

static bool empilhar(Pilha *p, char *trecho) {
    if (p->tamanho == p->capacidade) {
        size_t nova =
            p->capacidade == 0 ? 8 : p->capacidade * 2;
        char **itens =
            realloc(p->itens, nova * sizeof *itens);
        if (itens == NULL) {
            return false;
        }
        p->itens = itens;
        p->capacidade = nova;
    }
    p->itens[p->tamanho] = trecho;
    p->tamanho++;
    return true;
}

/* Libera os trechos. O vetor da pilha continua alocado. */
static void esvaziar(Pilha *p) {
    while (p->tamanho > 0) {
        p->tamanho--;
        free(p->itens[p->tamanho]);
    }
}

/* Põe o trecho no fim do texto e na pilha de desfazer. Se
 * faltar memória, nada muda. */
static bool aplicar(Editor *e, char *trecho) {
    size_t usado = strlen(e->texto);
    char *novo =
        realloc(e->texto, usado + strlen(trecho) + 1);
    if (novo == NULL) {
        return false;
    }
    e->texto = novo;
    if (!empilhar(&e->desfazer, trecho)) {
        return false;
    }
    strcpy(e->texto + usado, trecho);
    return true;
}

Editor *editor_criar(void) {
    Editor *e = calloc(1, sizeof *e);
    if (e == NULL) {
        return NULL;
    }
    e->texto = calloc(1, 1); /* só o '\0': texto vazio */
    if (e->texto == NULL) {
        free(e);
        return NULL;
    }
    return e;
}

void editor_liberar(Editor *e) {
    if (e == NULL) {
        return;
    }
    esvaziar(&e->desfazer);
    esvaziar(&e->refazer);
    free(e->desfazer.itens);
    free(e->refazer.itens);
    free(e->texto);
    free(e);
}

bool editor_escrever(Editor *e, const char *texto) {
    if (texto == NULL || texto[0] == '\0' ||
        strlen(texto) >= TRECHO_MAX) {
        return false;
    }
    char *copia = malloc(strlen(texto) + 1);
    if (copia == NULL) {
        return false;
    }
    strcpy(copia, texto);
    if (!aplicar(e, copia)) {
        free(copia);
        return false;
    }
    esvaziar(&e->refazer);
    return true;
}

bool editor_desfazer(Editor *e) {
    Pilha *p = &e->desfazer;
    if (p->tamanho == 0) {
        return false;
    }
    char *trecho = p->itens[p->tamanho - 1];
    if (!empilhar(&e->refazer, trecho)) {
        return false;
    }
    p->tamanho--;
    /* o trecho está no fim do texto: basta cortar */
    e->texto[strlen(e->texto) - strlen(trecho)] = '\0';
    return true;
}

bool editor_refazer(Editor *e) {
    Pilha *p = &e->refazer;
    if (p->tamanho == 0 ||
        !aplicar(e, p->itens[p->tamanho - 1])) {
        return false;
    }
    p->tamanho--;
    return true;
}

const char *editor_texto(const Editor *e) {
    return e->texto;
}
