#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char linha[32];
    printf("Quantidade: ");
    if (fgets(linha, sizeof linha, stdin) == NULL)
    {
        return 1;
    }
    char *fim;
    errno = 0;
    long valor = strtol(linha, &fim, 10);
    if (fim == linha)
    {
        printf("Nao e um numero.\n");
        return 1;
    }
    if (*fim != '\n' && *fim != '\0')
    {
        printf("Sobrou texto depois do numero: %s", fim);
        return 1;
    }
    if (errno == ERANGE)
    {
        printf("Numero grande demais.\n");
        return 1;
    }
    printf("Voce digitou %ld.\n", valor);
    return 0;
}
