#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "pastas.h"

static Pasta *montar(void)
{
    Pasta *raiz = pasta_criar("projeto", 0);
    assert(raiz != NULL);
    Pasta *src = pasta_adicionar(raiz, "src", 0);
    Pasta *docs = pasta_adicionar(raiz, "docs", 0);
    assert(src != NULL && docs != NULL);
    assert(pasta_adicionar(raiz, "Makefile", 150) != NULL);
    assert(pasta_adicionar(src, "main.c", 1200) != NULL);
    assert(pasta_adicionar(src, "lista.c", 800) != NULL);
    Pasta *imagens = pasta_adicionar(docs, "imagens", 0);
    assert(imagens != NULL);
    assert(pasta_adicionar(imagens, "logo.png", 5000) != NULL);
    assert(pasta_adicionar(docs, "manual.md", 300) != NULL);
    return raiz;
}

int main(void)
{
    /* nomes e tamanhos invalidos */
    assert(pasta_criar(NULL, 0) == NULL);
    assert(pasta_criar("", 0) == NULL);
    assert(pasta_criar("a/b", 0) == NULL);
    assert(pasta_criar("a", -1) == NULL);
    assert(pasta_criar("1234567890123456789012345678901234567890", 0) == NULL);
    Pasta *r = pasta_criar("1234567890123456789012345678901", 0); /* 31 caracteres: cabe */
    assert(r != NULL);
    assert(pasta_adicionar(NULL, "x", 0) == NULL);
    assert(pasta_adicionar(r, "", 0) == NULL);
    assert(pasta_adicionar(r, "a/b", 0) == NULL);
    assert(pasta_adicionar(r, "x", -5) == NULL);
    assert(pasta_total(r) == 0);
    pasta_liberar(r);
    pasta_liberar(NULL);
    assert(pasta_total(NULL) == 0);

    /* arvore de exemplo */
    Pasta *raiz = montar();
    assert(pasta_adicionar(raiz, "src", 0) == NULL); /* nome repetido entre irmaos */
    assert(pasta_adicionar(raiz, "Makefile", 1) == NULL);
    assert(pasta_total(raiz) == 7450);

    Pasta *logo = pasta_achar(raiz, "projeto/docs/imagens/logo.png");
    assert(logo != NULL);
    assert(pasta_total(logo) == 5000);
    Pasta *docs = pasta_achar(raiz, "projeto/docs");
    assert(docs != NULL && pasta_total(docs) == 5300);
    assert(pasta_achar(raiz, "projeto") == raiz);
    assert(pasta_achar(raiz, "projeto/src/main.c") != NULL);
    assert(pasta_achar(raiz, "src") == NULL);
    assert(pasta_achar(raiz, "projeto/nada") == NULL);
    assert(pasta_achar(raiz, "projeto/src/main.c/x") == NULL);
    assert(pasta_achar(raiz, "projeto/") == NULL);
    assert(pasta_achar(raiz, "projeto//src") == NULL);
    assert(pasta_achar(raiz, "/projeto") == NULL);
    assert(pasta_achar(raiz, "") == NULL);
    assert(pasta_achar(raiz, "proj") == NULL);
    assert(pasta_achar(raiz, "projetos") == NULL);
    assert(pasta_achar(NULL, "projeto") == NULL);

    /* caminho completo */
    char texto[512];
    assert(pasta_caminho(logo, texto, sizeof texto));
    assert(strcmp(texto, "projeto/docs/imagens/logo.png") == 0);
    assert(pasta_caminho(raiz, texto, sizeof texto));
    assert(strcmp(texto, "projeto") == 0);
    char curto[40];
    memset(curto, '#', sizeof curto);
    assert(!pasta_caminho(logo, curto, 20)); /* o caminho tem 29 caracteres */
    for (size_t i = 20; i < sizeof curto; i++)
    {
        assert(curto[i] == '#');
    }
    assert(pasta_caminho(raiz, curto, 8) && strcmp(curto, "projeto") == 0);
    assert(!pasta_caminho(raiz, curto, 7));
    assert(!pasta_caminho(NULL, curto, sizeof curto));

    /* relatorio */
    const char *esperado =
        "projeto: 7450\n"
        "  src: 2000\n"
        "    main.c: 1200\n"
        "    lista.c: 800\n"
        "  docs: 5300\n"
        "    imagens: 5000\n"
        "      logo.png: 5000\n"
        "    manual.md: 300\n"
        "  Makefile: 150\n";
    assert(pasta_relatorio(raiz, texto, sizeof texto));
    assert(strcmp(texto, esperado) == 0);
    char pequeno[60 + 4];
    memset(pequeno, '#', sizeof pequeno);
    assert(!pasta_relatorio(raiz, pequeno, 60));
    for (size_t i = 60; i < sizeof pequeno; i++)
    {
        assert(pequeno[i] == '#');
    }
    assert(!pasta_relatorio(NULL, texto, sizeof texto));

    /* remover */
    assert(!pasta_remover(raiz, "nada"));
    assert(!pasta_remover(NULL, "docs"));
    assert(pasta_remover(raiz, "docs")); /* tira docs com imagens, logo e manual */
    assert(pasta_achar(raiz, "projeto/docs") == NULL);
    assert(pasta_total(raiz) == 2150);
    assert(pasta_remover(raiz, "src"));
    assert(pasta_remover(raiz, "Makefile"));
    assert(pasta_total(raiz) == 0);
    assert(pasta_relatorio(raiz, texto, sizeof texto));
    assert(strcmp(texto, "projeto: 0\n") == 0);
    assert(pasta_adicionar(raiz, "docs", 0) != NULL); /* o nome removido pode voltar */
    pasta_liberar(raiz);

    /* muitos filhos e muitos niveis */
    raiz = pasta_criar("r", 0);
    assert(raiz != NULL);
    Pasta *atual = raiz;
    for (int i = 0; i < 200; i++)
    {
        char nome[16];
        snprintf(nome, sizeof nome, "n%d", i);
        Pasta *novo = pasta_adicionar(atual, nome, 1);
        assert(novo != NULL);
        atual = novo;
    }
    assert(pasta_total(raiz) == 200);
    char grande[2048];
    assert(pasta_caminho(atual, grande, sizeof grande));
    assert(strlen(grande) == 891);
    assert(!pasta_caminho(atual, texto, sizeof texto)); /* 891 caracteres nao cabem em 512 */
    for (int i = 0; i < 100; i++)
    {
        char nome[16];
        snprintf(nome, sizeof nome, "f%d", i);
        assert(pasta_adicionar(raiz, nome, 2) != NULL);
    }
    assert(pasta_total(raiz) == 400);
    pasta_liberar(raiz);

    printf("Todos os testes passaram.\n");
    return 0;
}
