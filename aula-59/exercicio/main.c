#include <stdio.h>
#include <string.h>

#include "estoque.h"

#define ARQUIVO "estoque.dat"

int main(void)
{
    Produto lista[MAX_PRODUTOS];
    int n = carregar_estoque(ARQUIVO, lista, MAX_PRODUTOS);
    printf("%d produto(s) carregado(s).\n", n);

    char linha[128];
    while (fgets(linha, sizeof linha, stdin) != NULL)
    {
        Produto p;
        int codigo, qtd;
        if (sscanf(linha, "cadastrar %d %30s %d %lf", &p.codigo, p.nome, &p.quantidade, &p.preco) == 4)
        {
            int antes = n;
            n = cadastrar(lista, n, p);
            printf(n > antes ? "Cadastrado.\n" : "Recusado.\n");
        }
        else if (sscanf(linha, "entrada %d %d", &codigo, &qtd) == 2)
        {
            printf(entrada(lista, n, codigo, qtd) ? "Entrada registrada.\n" : "Recusada.\n");
        }
        else if (sscanf(linha, "saida %d %d", &codigo, &qtd) == 2)
        {
            printf(saida(lista, n, codigo, qtd) ? "Saida registrada.\n" : "Recusada.\n");
        }
        else if (strcmp(linha, "listar\n") == 0)
        {
            for (int i = 0; i < n; i++)
            {
                printf("%d %s %d %.2f\n", lista[i].codigo, lista[i].nome, lista[i].quantidade, lista[i].preco);
            }
        }
        else if (strcmp(linha, "total\n") == 0)
        {
            printf("Valor total: %.2f\n", valor_total(lista, n));
        }
        else
        {
            printf("Comando invalido.\n");
        }
    }

    if (!salvar_estoque(ARQUIVO, lista, n))
    {
        printf("Erro ao salvar %s.\n", ARQUIVO);
        return 1;
    }
    return 0;
}
