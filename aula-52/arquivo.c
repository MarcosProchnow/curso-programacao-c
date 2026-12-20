#include <stdio.h>

typedef struct
{
    int id;
    char titulo[41];
    int aberto;
} Chamado;

void salvar(const Chamado lista[], int n)
{
    FILE *arq = fopen("chamados.txt", "w");
    for (int i = 0; i < n; i++)
    {
        fprintf(arq, "%d;%s;%d\n", lista[i].id, lista[i].titulo, lista[i].aberto);
    }
    fclose(arq);
}

int carregar(Chamado lista[], int max)
{
    FILE *arq = fopen("chamados.txt", "r");
    int n = 0;
    char linha[128];
    while (n < max && fgets(linha, sizeof linha, arq) != NULL)
    {
        Chamado c;
        sscanf(linha, "%d;%40[^;];%d", &c.id, c.titulo, &c.aberto);
        lista[n] = c;
        n++;
    }
    fclose(arq);
    return n;
}

int main(void)
{
    Chamado lista[3] = {{1, "Impressora parada", 1},
                        {2, "Sem internet", 1},
                        {3, "Senha esquecida", 0}};
    salvar(lista, 3);
    printf("3 chamados salvos\n");

    Chamado lidos[10];
    int n = carregar(lidos, 10);
    printf("%d chamados lidos\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("#%d %s (aberto: %d)\n", lidos[i].id, lidos[i].titulo, lidos[i].aberto);
    }
    return 0;
}
