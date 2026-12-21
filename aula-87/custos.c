#include <stdio.h>
#include <stdlib.h>

#define MAX 10000

typedef struct No
{
    int valor;
    struct No *prox;
} No;

void medir(int n)
{
    int vetor[MAX];
    No *lista = NULL;
    long deslocamentos = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j > 0; j--)
        {
            vetor[j] = vetor[j - 1];
            deslocamentos++;
        }
        vetor[0] = i;
        No *novo = malloc(sizeof *novo);
        if (novo == NULL)
        {
            break;
        }
        novo->valor = i;
        novo->prox = lista;
        lista = novo;
    }

    long passos = 0;
    for (const No *p = lista; p != NULL && p->prox != NULL; p = p->prox)
    {
        passos++;
    }

    printf("n = %d\n", n);
    printf("  inserir no inicio, vetor: %ld deslocamentos\n", deslocamentos);
    printf("  inserir no inicio, lista: %d ajustes\n", n);
    printf("  acessar o ultimo, vetor: 1 passo\n");
    printf("  acessar o ultimo, lista: %ld passos\n", passos);
    while (lista != NULL)
    {
        No *prox = lista->prox;
        free(lista);
        lista = prox;
    }
}

int main(void)
{
    medir(100);
    medir(1000);
    medir(10000);
    return 0;
}
