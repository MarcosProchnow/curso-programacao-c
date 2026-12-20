#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agenda.h"

#define ARQUIVO "agenda.txt"

static void ler_texto(const char pergunta[], char destino[], int tamanho)
{
    printf("%s", pergunta);
    if (fgets(destino, tamanho, stdin) == NULL)
    {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

int main(void)
{
    Contato agenda[MAX_CONTATOS];
    int n = carregar(ARQUIVO, agenda, MAX_CONTATOS);
    printf("%d contato(s) carregado(s).\n", n);

    char linha[16];
    int opcao = -1;
    while (opcao != 0)
    {
        printf("\n1 Adicionar\n2 Buscar\n3 Listar\n0 Sair\n> ");
        if (fgets(linha, sizeof linha, stdin) == NULL)
        {
            break;
        }
        opcao = (int)strtol(linha, NULL, 10);

        if (opcao == 1)
        {
            Contato novo;
            ler_texto("Nome: ", novo.nome, TAM_NOME);
            ler_texto("Telefone: ", novo.telefone, TAM_TELEFONE);
            int antes = n;
            n = adicionar(agenda, n, novo);
            printf(n > antes ? "Contato adicionado.\n" : "Contato recusado.\n");
        }
        else if (opcao == 2)
        {
            char nome[TAM_NOME];
            ler_texto("Nome: ", nome, TAM_NOME);
            int i = buscar(agenda, n, nome);
            if (i >= 0)
            {
                printf("%s: %s\n", agenda[i].nome, agenda[i].telefone);
            }
            else
            {
                printf("Contato nao encontrado.\n");
            }
        }
        else if (opcao == 3)
        {
            for (int i = 0; i < n; i++)
            {
                printf("%d. %s: %s\n", i + 1, agenda[i].nome, agenda[i].telefone);
            }
        }
    }

    if (!salvar(ARQUIVO, agenda, n))
    {
        printf("Erro ao salvar %s.\n", ARQUIVO);
        return 1;
    }
    printf("Agenda salva.\n");
    return 0;
}
