#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BALDES 8
#define CHAVE 24

typedef struct No
{
    char chave[CHAVE];
    int valor;
    struct No *prox;
} No;

typedef struct
{
    No *baldes[BALDES];
} Tabela;

unsigned indice(const char *chave)
{
    unsigned h = 5381;
    for (const char *p = chave; *p != '\0'; p++)
    {
        h = h * 33 + (unsigned char)*p;
    }
    return h % BALDES;
}

No *buscar(const Tabela *t, const char *chave)
{
    for (No *p = t->baldes[indice(chave)]; p != NULL; p = p->prox)
    {
        if (strcmp(p->chave, chave) == 0)
        {
            return p;
        }
    }
    return NULL;
}

int colocar(Tabela *t, const char *chave, int valor)
{
    if (strlen(chave) >= CHAVE)
    {
        return 0;
    }
    No *achado = buscar(t, chave);
    if (achado != NULL)
    {
        achado->valor = valor;
        return 1;
    }
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
    {
        return 0;
    }
    strcpy(novo->chave, chave);
    novo->valor = valor;
    unsigned i = indice(chave);
    novo->prox = t->baldes[i];
    t->baldes[i] = novo;
    return 1;
}

int remover(Tabela *t, const char *chave)
{
    No **p = &t->baldes[indice(chave)];
    while (*p != NULL && strcmp((*p)->chave, chave) != 0)
    {
        p = &(*p)->prox;
    }
    if (*p == NULL)
    {
        return 0;
    }
    No *morto = *p;
    *p = morto->prox;
    free(morto);
    return 1;
}

void liberar(Tabela *t)
{
    for (int i = 0; i < BALDES; i++)
    {
        No *p = t->baldes[i];
        while (p != NULL)
        {
            No *prox = p->prox;
            free(p);
            p = prox;
        }
        t->baldes[i] = NULL;
    }
}

void imprimir(const Tabela *t)
{
    for (int i = 0; i < BALDES; i++)
    {
        printf("[%d]", i);
        for (const No *p = t->baldes[i]; p != NULL; p = p->prox)
        {
            printf(" %s=%d", p->chave, p->valor);
        }
        printf("\n");
    }
}

int main(void)
{
    Tabela t;
    memset(&t, 0, sizeof t);
    const char *nomes[] = {"ana", "bia", "caio", "duda", "edu", "fabi", "gui", "hugo"};
    for (int i = 0; i < 8; i++)
    {
        colocar(&t, nomes[i], (i + 1) * 10);
    }
    imprimir(&t);
    colocar(&t, "bia", 25);
    const char *procurados[] = {"bia", "caio", "zeca"};
    for (int i = 0; i < 3; i++)
    {
        const No *n = buscar(&t, procurados[i]);
        if (n != NULL)
        {
            printf("%s: %d\n", procurados[i], n->valor);
        }
        else
        {
            printf("%s: nao existe\n", procurados[i]);
        }
    }
    printf("remove duda: %d\n", remover(&t, "duda"));
    imprimir(&t);
    liberar(&t);
    return 0;
}
