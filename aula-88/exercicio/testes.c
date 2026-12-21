#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "editor.h"

int main(void)
{
    Editor *e = editor_criar();
    assert(e != NULL);
    assert(strcmp(editor_texto(e), "") == 0);
    assert(!editor_desfazer(e));
    assert(!editor_refazer(e));

    assert(editor_escrever(e, "Ola"));
    assert(editor_escrever(e, " mundo"));
    assert(strcmp(editor_texto(e), "Ola mundo") == 0);

    assert(editor_desfazer(e));
    assert(strcmp(editor_texto(e), "Ola") == 0);
    assert(editor_refazer(e));
    assert(strcmp(editor_texto(e), "Ola mundo") == 0);
    assert(!editor_refazer(e));

    assert(editor_desfazer(e));
    assert(editor_desfazer(e));
    assert(strcmp(editor_texto(e), "") == 0);
    assert(!editor_desfazer(e));
    assert(editor_refazer(e));
    assert(editor_refazer(e));
    assert(strcmp(editor_texto(e), "Ola mundo") == 0);

    assert(editor_desfazer(e));
    assert(editor_escrever(e, "!"));
    assert(strcmp(editor_texto(e), "Ola!") == 0);
    assert(!editor_refazer(e));
    assert(editor_desfazer(e));
    assert(strcmp(editor_texto(e), "Ola") == 0);
    assert(editor_refazer(e));
    assert(strcmp(editor_texto(e), "Ola!") == 0);

    assert(!editor_escrever(e, NULL));
    assert(!editor_escrever(e, ""));
    char longo[TRECHO_MAX + 1];
    memset(longo, 'x', TRECHO_MAX);
    longo[TRECHO_MAX] = '\0';
    assert(!editor_escrever(e, longo));
    assert(strcmp(editor_texto(e), "Ola!") == 0);
    longo[TRECHO_MAX - 1] = '\0';
    assert(editor_escrever(e, longo));
    assert(strlen(editor_texto(e)) == 4 + (TRECHO_MAX - 1));
    assert(editor_desfazer(e));
    assert(strcmp(editor_texto(e), "Ola!") == 0);
    editor_liberar(e);

    e = editor_criar();
    assert(e != NULL);
    char esperado[4096] = "";
    for (int i = 0; i < 1000; i++)
    {
        char trecho[8];
        snprintf(trecho, sizeof trecho, "%d,", i % 10);
        assert(editor_escrever(e, trecho));
        strcat(esperado, trecho);
    }
    assert(strcmp(editor_texto(e), esperado) == 0);
    for (int i = 0; i < 1000; i++)
    {
        assert(editor_desfazer(e));
    }
    assert(strcmp(editor_texto(e), "") == 0);
    assert(!editor_desfazer(e));
    for (int i = 0; i < 1000; i++)
    {
        assert(editor_refazer(e));
    }
    assert(strcmp(editor_texto(e), esperado) == 0);
    assert(!editor_refazer(e));
    assert(editor_desfazer(e));
    assert(editor_desfazer(e));
    assert(editor_escrever(e, "fim"));
    assert(!editor_refazer(e));
    editor_liberar(e);

    editor_liberar(NULL);
    printf("Todos os testes passaram.\n");
    return 0;
}
