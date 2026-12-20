#include <stdio.h>

typedef enum
{
    BAIXA,
    MEDIA,
    ALTA
} Prioridade;

typedef enum
{
    ABERTO,
    EM_ATENDIMENTO,
    FECHADO
} Situacao;

typedef struct
{
    int id;
    char titulo[41];
    Prioridade prioridade;
    Situacao situacao;
} Chamado;

void escrever_prioridade(Prioridade p)
{
    switch (p)
    {
    case BAIXA:
        printf("baixa");
        break;
    case MEDIA:
        printf("media");
        break;
    case ALTA:
        printf("alta");
        break;
    }
}

void escrever_situacao(Situacao s)
{
    switch (s)
    {
    case ABERTO:
        printf("aberto");
        break;
    case EM_ATENDIMENTO:
        printf("em atendimento");
        break;
    case FECHADO:
        printf("fechado");
        break;
    }
}

void mostrar(Chamado c)
{
    printf("#%d %s | ", c.id, c.titulo);
    escrever_prioridade(c.prioridade);
    printf(" | ");
    escrever_situacao(c.situacao);
    printf("\n");
}

int main(void)
{
    Chamado c = {1, "Impressora parada", ALTA, ABERTO};
    mostrar(c);
    c.situacao = EM_ATENDIMENTO;
    mostrar(c);
    c.situacao = FECHADO;
    mostrar(c);
    return 0;
}
