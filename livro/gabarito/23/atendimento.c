#include "atendimento.h"

#include <stdlib.h>
#include <string.h>

/* Escolha das estruturas:
 * - Espera: heap de mínimo em um vetor que cresce. Entrar e
 *   sair custam O(log n). O número de ordem desempata.
 * - Histórico: lista com ponteiro para o último nó, porque
 *   só se acrescenta no fim e se percorre do começo. */

typedef struct {
    Chamado chamado;
    unsigned long ordem;
} Item;

typedef struct No {
    Chamado chamado;
    struct No *prox;
} No;

struct Atendimento {
    Item *itens; /* o heap: o próximo é itens[0] */
    size_t capacidade;
    size_t tamanho;
    unsigned long proxima_ordem;
    No *hist_inicio;
    No *hist_fim;
    size_t atendidos;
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
static void subir(Atendimento *a, size_t i) {
    while (i > 0) {
        size_t pai = (i - 1) / 2;
        if (!vem_antes(&a->itens[i], &a->itens[pai])) {
            break;
        }
        trocar(&a->itens[i], &a->itens[pai]);
        i = pai;
    }
}

/* O item i desce enquanto um dos filhos vier antes dele. */
static void descer(Atendimento *a, size_t i) {
    for (;;) {
        size_t menor = i;
        size_t esq = 2 * i + 1;
        size_t dir = 2 * i + 2;
        if (esq < a->tamanho &&
            vem_antes(&a->itens[esq], &a->itens[menor])) {
            menor = esq;
        }
        if (dir < a->tamanho &&
            vem_antes(&a->itens[dir], &a->itens[menor])) {
            menor = dir;
        }
        if (menor == i) {
            return;
        }
        trocar(&a->itens[i], &a->itens[menor]);
        i = menor;
    }
}

Atendimento *atendimento_criar(void) {
    return calloc(1, sizeof(Atendimento));
}

void atendimento_liberar(Atendimento *a) {
    if (a == NULL) {
        return;
    }
    No *no = a->hist_inicio;
    while (no != NULL) {
        No *prox = no->prox;
        free(no);
        no = prox;
    }
    free(a->itens);
    free(a);
}

bool atendimento_entrar(Atendimento *a, const Chamado *c) {
    if (a == NULL || !chamado_valido(c)) {
        return false;
    }
    if (a->tamanho == a->capacidade) {
        size_t nova =
            a->capacidade == 0 ? 8 : a->capacidade * 2;
        Item *novos = realloc(a->itens, nova * sizeof(Item));
        if (novos == NULL) {
            return false;
        }
        a->itens = novos;
        a->capacidade = nova;
    }
    a->itens[a->tamanho].chamado = *c;
    a->itens[a->tamanho].ordem = a->proxima_ordem++;
    a->tamanho++;
    subir(a, a->tamanho - 1);
    return true;
}

bool atendimento_proximo(Atendimento *a, Chamado *saida) {
    if (a == NULL || a->tamanho == 0) {
        return false;
    }
    /* reserva o nó do histórico antes de mexer na fila */
    No *no = malloc(sizeof(No));
    if (no == NULL) {
        return false;
    }
    no->chamado = a->itens[0].chamado;
    no->prox = NULL;
    if (saida != NULL) {
        *saida = no->chamado;
    }

    /* tira da fila: o último item vai para o topo e desce */
    a->tamanho--;
    if (a->tamanho > 0) {
        a->itens[0] = a->itens[a->tamanho];
        descer(a, 0);
    }

    /* acrescenta ao fim do histórico */
    if (a->hist_fim == NULL) {
        a->hist_inicio = no;
    } else {
        a->hist_fim->prox = no;
    }
    a->hist_fim = no;
    a->atendidos++;
    return true;
}

bool atendimento_ver(const Atendimento *a, Chamado *saida) {
    if (a == NULL || a->tamanho == 0) {
        return false;
    }
    if (saida != NULL) {
        *saida = a->itens[0].chamado;
    }
    return true;
}

size_t atendimento_esperando(const Atendimento *a) {
    return a == NULL ? 0 : a->tamanho;
}

size_t atendimento_atendidos(const Atendimento *a) {
    return a == NULL ? 0 : a->atendidos;
}

/* A mesma regra, no formato que qsort pede. */
static int comparar_itens(const void *x, const void *y) {
    const Item *a = x;
    const Item *b = y;
    if (vem_antes(a, b)) {
        return -1;
    }
    return vem_antes(b, a) ? 1 : 0;
}

bool atendimento_listar_espera(
    const Atendimento *a,
    void (*visita)(const Chamado *c, void *contexto),
    void *contexto) {
    if (a == NULL || visita == NULL) {
        return false;
    }
    if (a->tamanho == 0) {
        return true;
    }
    /* o vetor do heap não está em ordem: ordena uma cópia */
    Item *copia = malloc(a->tamanho * sizeof(Item));
    if (copia == NULL) {
        return false;
    }
    memcpy(copia, a->itens, a->tamanho * sizeof(Item));
    qsort(copia, a->tamanho, sizeof(Item), comparar_itens);
    for (size_t i = 0; i < a->tamanho; i++) {
        visita(&copia[i].chamado, contexto);
    }
    free(copia);
    return true;
}

void atendimento_listar_historico(
    const Atendimento *a,
    void (*visita)(const Chamado *c, void *contexto),
    void *contexto) {
    if (a == NULL || visita == NULL) {
        return;
    }
    for (const No *no = a->hist_inicio; no != NULL;
         no = no->prox) {
        visita(&no->chamado, contexto);
    }
}
