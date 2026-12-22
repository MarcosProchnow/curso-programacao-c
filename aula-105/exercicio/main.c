#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "sistema.h"

#define ARQUIVO "chamados.txt"

static void mostrar(const Chamado *c, void *contexto)
{
    (void)contexto;
    printf("  #%d  prioridade %d  %s\n", c->numero, c->prioridade, c->titulo);
}

static void ajuda(void)
{
    printf("Comandos:\n"
           "  novo NUMERO PRIORIDADE TITULO   abre um chamado (prioridade de 1 a %d)\n"
           "  buscar NUMERO                   mostra um chamado\n"
           "  atender                         atende o proximo da fila\n"
           "  fila                            lista quem espera\n"
           "  historico                       lista quem ja foi atendido\n"
           "  salvar                          grava em " ARQUIVO "\n"
           "  sair                            salva e encerra\n",
           PRIORIDADE_MAX);
}

int main(void)
{
    Sistema *s = sistema_criar();
    if (s == NULL)
    {
        fprintf(stderr, "Sem memoria.\n");
        return 1;
    }

    size_t ignoradas = 0;
    errno = 0;
    if (sistema_carregar(s, ARQUIVO, stderr, &ignoradas))
    {
        printf("Carregado de " ARQUIVO ": %zu esperando, %zu atendidos", sistema_esperando(s), sistema_atendidos(s));
        printf(ignoradas > 0 ? " (%zu linhas ignoradas).\n" : ".\n", ignoradas);
    }
    else if (errno != ENOENT)
    {
        /* O arquivo existe, mas nao foi carregado: sair aqui, para nao gravar por cima dele. */
        perror("Nao consegui carregar " ARQUIVO);
        sistema_liberar(s);
        return 1;
    }
    else
    {
        printf("Comecando vazio (sem " ARQUIVO ").\n");
    }
    ajuda();

    char linha[128];
    for (;;)
    {
        printf("> ");
        if (fgets(linha, sizeof linha, stdin) == NULL)
        {
            break;
        }
        linha[strcspn(linha, "\n")] = '\0';

        Chamado c;
        int numero;
        int prioridade;
        char titulo[TITULO_MAX];
        if (sscanf(linha, "novo %d %d %47[^\n]", &numero, &prioridade, titulo) == 3)
        {
            c.numero = numero;
            c.prioridade = prioridade;
            strcpy(c.titulo, titulo);
            printf(sistema_abrir(s, &c) ? "Chamado %d aberto.\n" : "Chamado %d recusado (invalido ou numero repetido).\n", numero);
        }
        else if (sscanf(linha, "buscar %d", &numero) == 1)
        {
            const Chamado *achado = sistema_buscar(s, numero);
            if (achado != NULL)
            {
                mostrar(achado, NULL);
            }
            else
            {
                printf("Chamado %d nao existe.\n", numero);
            }
        }
        else if (strcmp(linha, "atender") == 0)
        {
            if (sistema_atender(s, &c))
            {
                printf("Atendendo:\n");
                mostrar(&c, NULL);
            }
            else
            {
                printf("Ninguem esperando.\n");
            }
        }
        else if (strcmp(linha, "fila") == 0)
        {
            printf("Esperando (%zu):\n", sistema_esperando(s));
            sistema_listar_espera(s, mostrar, NULL);
        }
        else if (strcmp(linha, "historico") == 0)
        {
            printf("Atendidos (%zu):\n", sistema_atendidos(s));
            sistema_listar_historico(s, mostrar, NULL);
        }
        else if (strcmp(linha, "salvar") == 0)
        {
            printf(sistema_salvar(s, ARQUIVO) ? "Salvo em " ARQUIVO ".\n" : "Nao consegui salvar.\n");
        }
        else if (strcmp(linha, "sair") == 0)
        {
            break;
        }
        else if (linha[0] != '\0')
        {
            ajuda();
        }
    }

    if (!sistema_salvar(s, ARQUIVO))
    {
        fprintf(stderr, "Nao consegui salvar em " ARQUIVO ".\n");
    }
    sistema_liberar(s);
    return 0;
}
