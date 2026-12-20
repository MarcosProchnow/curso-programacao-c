#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "agenda.h"

#define TESTE "teste-agenda.txt"

static Contato fazer(const char nome[], const char telefone[])
{
    Contato c;
    strcpy(c.nome, nome);
    strcpy(c.telefone, telefone);
    return c;
}

int main(void)
{
    Contato lista[MAX_CONTATOS];
    int n = 0;

    n = adicionar(lista, n, fazer("Ana", "1111"));
    n = adicionar(lista, n, fazer("Bruno", "2222"));
    assert(n == 2);
    assert(adicionar(lista, n, fazer("", "3333")) == 2);
    assert(buscar(lista, n, "Bruno") == 1);
    assert(buscar(lista, n, "Carla") == -1);
    assert(buscar(lista, 0, "Ana") == -1);

    Contato cheia[MAX_CONTATOS];
    int m = 0;
    for (int i = 0; i < MAX_CONTATOS; i++)
    {
        m = adicionar(cheia, m, fazer("X", "0"));
    }
    assert(m == MAX_CONTATOS);
    assert(adicionar(cheia, m, fazer("Y", "0")) == MAX_CONTATOS);

    remove(TESTE);
    Contato lido[MAX_CONTATOS];
    assert(carregar(TESTE, lido, MAX_CONTATOS) == 0);

    assert(salvar(TESTE, lista, n) == 1);
    int k = carregar(TESTE, lido, MAX_CONTATOS);
    assert(k == 2);
    assert(strcmp(lido[0].nome, "Ana") == 0);
    assert(strcmp(lido[1].telefone, "2222") == 0);
    assert(carregar(TESTE, lido, 1) == 1);

    FILE *arq = fopen(TESTE, "w");
    assert(arq != NULL);
    fputs("Ana;1111\nlinha sem separador\n;9999\nCarla;\nDaniel;4444\n\n", arq);
    fclose(arq);
    k = carregar(TESTE, lido, MAX_CONTATOS);
    assert(k == 2);
    assert(strcmp(lido[1].nome, "Daniel") == 0);

    assert(salvar("pasta-que-nao-existe/agenda.txt", lista, n) == 0);

    remove(TESTE);
    printf("ok\n");
    return 0;
}
