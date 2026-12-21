#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arquivo.h"

static void gravar(const char *caminho, const void *dados, size_t n)
{
    FILE *f = fopen(caminho, "wb");
    assert(f != NULL);
    assert(fwrite(dados, 1, n, f) == n);
    fclose(f);
}

int main(void)
{
    size_t n = 99;
    char *d;

    /* arquivo pequeno */
    gravar("t_pequeno.bin", "ola", 3);
    d = carregar_arquivo("t_pequeno.bin", &n);
    assert(d != NULL && n == 3 && memcmp(d, "ola", 3) == 0 && d[3] == '\0');
    free(d);

    /* acentos: os bytes UTF-8 chegam como foram gravados, sem interpretacao */
    const char acentos[] = "a\xc3\xa7\xc3\xa3o";
    gravar("t_acentos.bin", acentos, 6);
    d = carregar_arquivo("t_acentos.bin", &n);
    assert(d != NULL && n == 6 && memcmp(d, acentos, 6) == 0);
    free(d);

    /* bytes zero e 0xFF no meio: nada de parar no primeiro '\0' */
    const unsigned char binario[] = {'a', 0, 'b', 0xFF};
    gravar("t_binario.bin", binario, sizeof binario);
    d = carregar_arquivo("t_binario.bin", &n);
    assert(d != NULL && n == 4 && memcmp(d, binario, 4) == 0);
    free(d);

    /* arquivo grande: obriga o bloco a crescer varias vezes */
    unsigned char *grande = malloc(100000);
    assert(grande != NULL);
    for (size_t i = 0; i < 100000; i++)
    {
        grande[i] = (unsigned char)(i % 251);
    }
    gravar("t_grande.bin", grande, 100000);
    d = carregar_arquivo("t_grande.bin", &n);
    assert(d != NULL && n == 100000 && memcmp(d, grande, 100000) == 0);
    free(d);
    free(grande);

    /* arquivo vazio: bloco valido, tamanho zero */
    gravar("t_vazio.bin", "", 0);
    n = 99;
    d = carregar_arquivo("t_vazio.bin", &n);
    assert(d != NULL && n == 0 && d[0] == '\0');
    free(d);

    /* arquivo que nao existe */
    n = 99;
    d = carregar_arquivo("t_nao_existe.bin", &n);
    assert(d == NULL && n == 0);

    /* falha de leitura: um diretorio abre, mas nao pode ser lido */
    n = 99;
    d = carregar_arquivo(".", &n);
    assert(d == NULL && n == 0);

    remove("t_pequeno.bin");
    remove("t_acentos.bin");
    remove("t_binario.bin");
    remove("t_grande.bin");
    remove("t_vazio.bin");

    printf("Todos os testes passaram.\n");
    return 0;
}
