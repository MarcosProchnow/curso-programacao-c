#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define TITULO_MAX 48   /* 47 bytes, mais o '\0' */
#define PRIORIDADE_MAX 5

typedef struct {
    int numero;
    int prioridade;     /* 1 é a mais urgente */
    char titulo[TITULO_MAX];
} Chamado;

bool chamado_valido(const Chamado *c) {
    return c != NULL && c->numero > 0
        && c->prioridade >= 1
        && c->prioridade <= PRIORIDADE_MAX
        && c->titulo[0] != '\0'
        && memchr(c->titulo, '\0', TITULO_MAX) != NULL
        && strpbrk(c->titulo, ";\n\r") == NULL;
}

int main(void) {
    Chamado bom = {1, 2, "Sem acesso à rede"};
    Chamado ruim = {2, 9, "prioridade errada"};
    Chamado quebra = {3, 1, "rede; e telefone"};

    assert(chamado_valido(&bom));
    assert(!chamado_valido(&ruim));
    assert(!chamado_valido(&quebra));
    printf("validação: ok\n");
    return 0;
}
