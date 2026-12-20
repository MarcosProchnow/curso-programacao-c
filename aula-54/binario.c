#include <stdio.h>

typedef struct
{
    int id;
    char titulo[41];
    int aberto;
} Chamado;

int main(void)
{
    Chamado lista[3] = {{1, "Impressora parada", 1},
                        {2, "Sem internet", 1},
                        {3, "Senha esquecida", 0}};

    FILE *arq = fopen("chamados.dat", "wb");
    if (arq == NULL)
    {
        perror("chamados.dat");
        return 1;
    }
    int gravados = (int)fwrite(lista, sizeof(Chamado), 3, arq);
    fclose(arq);
    printf("%d registros gravados, %d bytes cada\n", gravados, (int)sizeof(Chamado));

    Chamado lidos[3];
    arq = fopen("chamados.dat", "rb");
    if (arq == NULL)
    {
        perror("chamados.dat");
        return 1;
    }
    int quantos = (int)fread(lidos, sizeof(Chamado), 3, arq);
    fclose(arq);
    printf("%d registros lidos\n", quantos);
    for (int i = 0; i < quantos; i++)
    {
        printf("#%d %s (aberto: %d)\n", lidos[i].id, lidos[i].titulo, lidos[i].aberto);
    }
    return 0;
}
