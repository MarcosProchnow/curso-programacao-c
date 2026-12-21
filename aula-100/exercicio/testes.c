#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "palavras.h"

int main(void)
{
    assert(!contador_adicionar_texto(NULL, "texto"));
    contador_liberar(NULL);

    Contador *c = contador_criar();
    assert(c != NULL);
    assert(!contador_adicionar_texto(c, NULL));
    assert(contador_total(c) == 0 && contador_distintas(c) == 0);
    assert(contador_adicionar_texto(c, ""));
    assert(contador_adicionar_texto(c, "  ,;!? 123 \n\t "));
    assert(contador_total(c) == 0);
    char texto[4096];
    assert(contador_relatorio(c, 5, texto, sizeof texto));
    assert(strcmp(texto, "") == 0);

    /* contagem e ordem */
    assert(contador_adicionar_texto(c, "O gato viu o GATO, e o gato fugiu! gato2 casa Casa"));
    assert(contador_total(c) == 12);
    assert(contador_distintas(c) == 6);
    assert(contador_de(c, "gato") == 4);
    assert(contador_de(c, "o") == 3);
    assert(contador_de(c, "casa") == 2);
    assert(contador_de(c, "viu") == 1);
    assert(contador_de(c, "cachorro") == 0);
    assert(contador_de(c, NULL) == 0);
    assert(contador_relatorio(c, 3, texto, sizeof texto));
    assert(strcmp(texto, "gato: 4\no: 3\ncasa: 2\n") == 0);
    assert(contador_relatorio(c, 100, texto, sizeof texto));
    assert(strcmp(texto, "gato: 4\no: 3\ncasa: 2\ne: 1\nfugiu: 1\nviu: 1\n") == 0); /* empate: ordem alfabetica */
    assert(contador_relatorio(c, 0, texto, sizeof texto));
    assert(strcmp(texto, "") == 0);

    /* soma em varias chamadas */
    assert(contador_adicionar_texto(c, "Gato\nGATO"));
    assert(contador_de(c, "gato") == 6);
    assert(contador_total(c) == 14);
    assert(contador_distintas(c) == 6);

    /* buffer pequeno */
    char pequeno[10 + 4];
    memset(pequeno, '#', sizeof pequeno);
    assert(!contador_relatorio(c, 3, pequeno, 10)); /* "gato: 6\no: 3\n..." nao cabe em 10 bytes */
    for (size_t i = 10; i < sizeof pequeno; i++)
    {
        assert(pequeno[i] == '#');
    }
    assert(!contador_relatorio(c, 3, pequeno, 0));
    contador_liberar(c);

    /* separadores */
    c = contador_criar();
    assert(c != NULL);
    assert(contador_adicionar_texto(c, "a1b2c3 x-y_z a,b"));
    assert(contador_total(c) == 8);
    assert(contador_distintas(c) == 6);
    assert(contador_de(c, "a") == 2 && contador_de(c, "b") == 2 && contador_de(c, "z") == 1);
    contador_liberar(c);

    /* letras acentuadas: bytes acima de 127 sao letras, e so A a Z viram minusculas */
    c = contador_criar();
    assert(c != NULL);
    assert(contador_adicionar_texto(c, "ação Ação ÁGUA água"));
    assert(contador_total(c) == 4);
    assert(contador_distintas(c) == 3);
    assert(contador_de(c, "ação") == 2);
    assert(contador_de(c, "água") == 1);
    assert(contador_de(c, "Água") == 1);
    contador_liberar(c);

    /* palavras grandes demais sao ignoradas */
    c = contador_criar();
    assert(c != NULL);
    char trinta_e_uma[32];
    char trinta_e_duas[33];
    memset(trinta_e_uma, 'k', 31);
    trinta_e_uma[31] = '\0';
    memset(trinta_e_duas, 'k', 32);
    trinta_e_duas[32] = '\0';
    snprintf(texto, sizeof texto, "%s %s depois", trinta_e_duas, trinta_e_uma);
    assert(contador_adicionar_texto(c, texto));
    assert(contador_total(c) == 2);
    assert(contador_distintas(c) == 2);
    assert(contador_de(c, trinta_e_uma) == 1);
    assert(contador_de(c, "depois") == 1);
    contador_liberar(c);

    /* muitas palavras diferentes: colisoes */
    c = contador_criar();
    assert(c != NULL);
    static char grande[3000 * 4 + 1];
    size_t pos = 0;
    for (int i = 0; i < 3000; i++)
    {
        grande[pos++] = (char)('a' + i / 676);
        grande[pos++] = (char)('a' + i / 26 % 26);
        grande[pos++] = (char)('a' + i % 26);
        grande[pos++] = ' ';
    }
    grande[pos] = '\0';
    assert(contador_adicionar_texto(c, grande));
    assert(contador_distintas(c) == 3000 && contador_total(c) == 3000);
    assert(contador_adicionar_texto(c, grande));
    assert(contador_distintas(c) == 3000 && contador_total(c) == 6000);
    assert(contador_de(c, "aaa") == 2 && contador_de(c, "zzz") == 0 && contador_de(c, "eba") == 2);
    static char saida[3000 * 12];
    assert(contador_relatorio(c, 3000, saida, sizeof saida));
    assert(strncmp(saida, "aaa: 2\naab: 2\naac: 2\n", 21) == 0);
    contador_liberar(c);

    printf("Todos os testes passaram.\n");
    return 0;
}
