#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No
{
    char nome[24];
    struct No *filho;
    struct No *irmao;
} No;

No *criar(const char *nome)
{
    No *n = calloc(1, sizeof *n);
    if (n == NULL)
    {
        return NULL;
    }
    snprintf(n->nome, sizeof n->nome, "%s", nome);
    return n;
}

No *adicionar_filho(No *pai, const char *nome)
{
    No *novo = criar(nome);
    if (novo == NULL)
    {
        return NULL;
    }
    if (pai->filho == NULL)
    {
        pai->filho = novo;
        return novo;
    }
    No *ultimo = pai->filho;
    while (ultimo->irmao != NULL)
    {
        ultimo = ultimo->irmao;
    }
    ultimo->irmao = novo;
    return novo;
}

void mostrar(const No *no, int nivel)
{
    printf("%*s%s\n", nivel * 2, "", no->nome);
    for (const No *f = no->filho; f != NULL; f = f->irmao)
    {
        mostrar(f, nivel + 1);
    }
}

int contar(const No *no)
{
    int total = 1;
    for (const No *f = no->filho; f != NULL; f = f->irmao)
    {
        total += contar(f);
    }
    return total;
}

void liberar(No *no)
{
    No *f = no->filho;
    while (f != NULL)
    {
        No *prox = f->irmao;
        liberar(f);
        f = prox;
    }
    free(no);
}

int main(void)
{
    No *raiz = criar("projeto");
    if (raiz == NULL)
    {
        return 1;
    }
    No *src = adicionar_filho(raiz, "src");
    No *docs = adicionar_filho(raiz, "docs");
    adicionar_filho(raiz, "Makefile");
    if (src != NULL)
    {
        adicionar_filho(src, "main.c");
        adicionar_filho(src, "lista.c");
    }
    if (docs != NULL)
    {
        No *img = adicionar_filho(docs, "imagens");
        adicionar_filho(docs, "manual.md");
        if (img != NULL)
        {
            adicionar_filho(img, "logo.png");
        }
    }
    mostrar(raiz, 0);
    printf("total: %d\n", contar(raiz));
    liberar(raiz);
    return 0;
}
