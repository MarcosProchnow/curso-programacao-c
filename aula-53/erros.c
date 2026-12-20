#include <stdio.h>

typedef struct
{
    int id;
    char titulo[41];
    int aberto;
} Chamado;

int salvar(const char caminho[], const Chamado lista[], int n)
{
    FILE *arq = fopen(caminho, "w");
    if (arq == NULL)
    {
        perror(caminho);
        return 0;
    }
    for (int i = 0; i < n; i++)
    {
        fprintf(arq, "%d;%s;%d\n", lista[i].id, lista[i].titulo, lista[i].aberto);
    }
    fclose(arq);
    return 1;
}

int carregar(const char caminho[], Chamado lista[], int max)
{
    FILE *arq = fopen(caminho, "r");
    if (arq == NULL)
    {
        return 0;
    }
    int n = 0;
    char linha[128];
    while (n < max && fgets(linha, sizeof linha, arq) != NULL)
    {
        Chamado c;
        if (sscanf(linha, "%d;%40[^;];%d", &c.id, c.titulo, &c.aberto) != 3)
        {
            printf("Linha ignorada: %s", linha);
            continue;
        }
        lista[n] = c;
        n++;
    }
    fclose(arq);
    return n;
}

int main(void)
{
    Chamado lista[10];

    int n = carregar("nao-existe.txt", lista, 10);
    printf("Arquivo ausente: %d chamado(s)\n", n);

    n = carregar("chamados.txt", lista, 10);
    printf("Arquivo com defeito: %d chamado(s) validos\n", n);

    if (!salvar("pasta-que-nao-existe/chamados.txt", lista, n))
    {
        printf("Nao foi possivel salvar\n");
    }
    return 0;
}
