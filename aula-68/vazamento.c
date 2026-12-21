#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *copiar(const char *texto)
{
    char *novo = malloc(strlen(texto) + 1);
    if (novo == NULL)
    {
        return NULL;
    }
    strcpy(novo, texto);
    return novo;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
    {
        char *c = copiar("Impressora parada");
        if (c == NULL)
        {
            return 1;
        }
        printf("copia %d: %s\n", i, c);
        free(c);
    }
    return 0;
}
