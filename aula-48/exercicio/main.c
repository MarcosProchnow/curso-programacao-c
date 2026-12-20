#include <stdio.h>
#include <string.h>

#include "textos.h"

#define TAM 1024

int main(void)
{
    char linha[TAM];

    if (fgets(linha, sizeof linha, stdin) == NULL)
    {
        printf("Nenhum texto.\n");
        return 0;
    }

    size_t n = strlen(linha);
    if (n > 0 && linha[n - 1] == '\n')
    {
        linha[n - 1] = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        printf("Linha longa: usados os primeiros %d caracteres.\n", TAM - 1);
    }

    printf("Palavras: %d\n", contar_palavras(linha));
    printf("Letras: %d\n", contar_letras(linha));
    printf("Maior palavra: %d\n", tamanho_maior_palavra(linha));
    return 0;
}
