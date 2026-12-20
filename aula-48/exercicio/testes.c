#include <assert.h>
#include <stdio.h>

#include "textos.h"

int main(void)
{
    assert(contar_palavras("") == 0);
    assert(contar_palavras("   ") == 0);
    assert(contar_palavras("ola") == 1);
    assert(contar_palavras("ola mundo") == 2);
    assert(contar_palavras("  ola    mundo  ") == 2);
    assert(contar_palavras("a\tb\nc") == 3);

    assert(contar_letras("") == 0);
    assert(contar_letras("Ola, mundo 42!") == 8);
    assert(contar_letras("123 !?") == 0);

    assert(tamanho_maior_palavra("") == 0);
    assert(tamanho_maior_palavra("um dois tres") == 4);
    assert(tamanho_maior_palavra("  curto   enorme  ") == 6);
    assert(tamanho_maior_palavra("ola, mundo!") == 6);

    printf("ok\n");
    return 0;
}
