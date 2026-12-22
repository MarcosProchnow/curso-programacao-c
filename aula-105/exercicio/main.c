#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sistema.h"

#define ARQUIVO "chamados.txt"
#define COPIA "chamados.defeitos.txt"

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

/* Le uma linha inteira. 1: leu; 0: nao coube em tam bytes ou tem byte nulo, e foi descartada; EOF: fim da entrada. */
static int ler_linha(char *linha, size_t tam)
{
    size_t n = 0;
    bool coube = true;
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (c != '\0' && n + 1 < tam)
        {
            linha[n++] = (char)c;
        }
        else
        {
            coube = false;
        }
    }
    linha[n] = '\0';
    if (c == EOF && n == 0 && coube)
    {
        return EOF;
    }
    return coube;
}

/* Le um int no comeco de texto e pula os espacos seguintes. Devolve onde parou, ou NULL se nao for um int. */
static const char *ler_numero(const char *texto, int *saida)
{
    char *fim;
    errno = 0;
    long n = strtol(texto, &fim, 10);
    if (fim == texto || (*fim != ' ' && *fim != '\0') || errno == ERANGE || n < INT_MIN || n > INT_MAX)
    {
        return NULL;
    }
    *saida = (int)n;
    return fim + strspn(fim, " ");
}

/* Trata "novo NUMERO PRIORIDADE TITULO"; texto comeca no numero. Recusa em vez de cortar. */
static void abrir(Sistema *s, const char *texto)
{
    Chamado c;
    const char *p = ler_numero(texto, &c.numero);
    if (p != NULL)
    {
        p = ler_numero(p, &c.prioridade);
    }
    if (p == NULL)
    {
        printf("Numero invalido. Use: novo NUMERO PRIORIDADE TITULO\n");
        return;
    }
    int tam = snprintf(c.titulo, sizeof c.titulo, "%s", p);
    if (tam < 0 || (size_t)tam >= sizeof c.titulo)
    {
        printf("Titulo longo demais: o limite e %zu bytes.\n", sizeof c.titulo - 1);
        return;
    }
    if (sistema_abrir(s, &c))
    {
        printf("Chamado %d aberto.\n", c.numero);
    }
    else
    {
        printf("Chamado %d recusado (invalido ou numero repetido).\n", c.numero);
    }
}

/* Acrescenta o conteudo de ARQUIVO ao fim de COPIA, para as linhas ignoradas nao se perderem. */
static bool guardar_copia(void)
{
    FILE *origem = fopen(ARQUIVO, "rb");
    if (origem == NULL)
    {
        return false;
    }
    FILE *copia = fopen(COPIA, "ab");
    if (copia == NULL)
    {
        fclose(origem);
        return false;
    }
    int c;
    while ((c = getc(origem)) != EOF)
    {
        putc(c, copia);
    }
    putc('\n', copia);
    bool ok = !ferror(origem) && !ferror(copia);
    fclose(origem);
    return fclose(copia) == 0 && ok;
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
        printf("Carregado de " ARQUIVO ". Esperando: %zu. Atendidos: %zu.\n", sistema_esperando(s), sistema_atendidos(s));
        if (ignoradas > 0)
        {
            /* Ao salvar, as linhas ignoradas somem de ARQUIVO: sem uma copia, sair aqui. */
            if (!guardar_copia())
            {
                fprintf(stderr, "Nao consegui guardar uma copia de " ARQUIVO " em " COPIA ".\n");
                sistema_liberar(s);
                return 1;
            }
            printf("Linhas ignoradas: %zu.\nCopia do arquivo original em " COPIA ".\n", ignoradas);
        }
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

    char linha[256];
    bool salvou = false;
    for (;;)
    {
        printf("> ");
        int lida = ler_linha(linha, sizeof linha);
        if (lida == EOF)
        {
            break;
        }
        if (lida == 0)
        {
            printf("Linha longa demais ou com byte nulo: nada foi feito.\n");
            continue;
        }

        Chamado c;
        int numero;
        if (strncmp(linha, "novo ", 5) == 0)
        {
            abrir(s, linha + 5);
        }
        else if (strncmp(linha, "buscar ", 7) == 0)
        {
            const char *resto = ler_numero(linha + 7, &numero);
            if (resto == NULL || *resto != '\0')
            {
                printf("Numero invalido. Use: buscar NUMERO\n");
                continue;
            }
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
            salvou = sistema_salvar(s, ARQUIVO);
            if (salvou)
            {
                break;
            }
            printf("Nao consegui salvar, e o programa continua aberto.\n"
                   "Tente de novo, ou tecle Ctrl+D para sair sem salvar.\n");
        }
        else if (linha[0] != '\0')
        {
            ajuda();
        }
    }

    if (!salvou)
    {
        /* a entrada acabou sem o comando sair */
        salvou = sistema_salvar(s, ARQUIVO);
    }
    if (!salvou)
    {
        fprintf(stderr, "Nao consegui salvar em " ARQUIVO ".\n");
    }
    sistema_liberar(s);
    return salvou ? 0 : 1;
}
