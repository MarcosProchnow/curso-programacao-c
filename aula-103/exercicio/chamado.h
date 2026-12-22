#ifndef CHAMADO_H
#define CHAMADO_H

#include <stdbool.h>

#define TITULO_MAX 48 /* titulo com ate 47 caracteres, mais o '\0' */
#define PRIORIDADE_MAX 5

typedef struct
{
    int numero;     /* identificador do chamado, maior que zero */
    int prioridade; /* de 1 (mais urgente) a PRIORIDADE_MAX (menos urgente) */
    char titulo[TITULO_MAX];
} Chamado;

/*
 * Um chamado e valido se: c nao for NULL, o numero for maior que zero, a prioridade estiver entre 1 e PRIORIDADE_MAX
 * e o titulo for nao vazio, terminar em '\0' dentro de TITULO_MAX bytes e nao tiver ';', '\n' nem '\r'
 * (esses caracteres quebrariam o arquivo da etapa 3).
 */
bool chamado_valido(const Chamado *c);

#endif
