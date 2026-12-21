#ifndef TRIAGEM_H
#define TRIAGEM_H

#include <stdbool.h>
#include <stddef.h>

#define TITULO_MAX 48 /* titulo com ate 47 caracteres, mais o '\0' */
#define PRIORIDADE_MAX 5

typedef struct
{
    int numero;
    int prioridade; /* de 1 (mais urgente) a PRIORIDADE_MAX (menos urgente) */
    char titulo[TITULO_MAX];
} Chamado;

typedef struct Triagem Triagem;

/* Cria uma triagem com espaco para 'capacidade' chamados. Devolve NULL se capacidade for 0 ou faltar memoria. */
Triagem *triagem_criar(size_t capacidade);

/* Libera a triagem. Aceita NULL. */
void triagem_liberar(Triagem *t);

/*
 * Coloca o chamado na triagem. Devolve false, sem alterar nada, se: a triagem estiver cheia,
 * a prioridade nao estiver entre 1 e PRIORIDADE_MAX, ou o titulo for vazio, nao terminar em '\0' dentro de TITULO_MAX bytes,
 * ou contiver ';' ou '\n' (que quebrariam o arquivo).
 */
bool triagem_entrar(Triagem *t, const Chamado *c);

/*
 * Tira da triagem o chamado mais urgente (menor prioridade) e o copia em *saida.
 * Com a mesma prioridade, sai primeiro quem ENTROU primeiro. Devolve false se estiver vazia.
 */
bool triagem_proximo(Triagem *t, Chamado *saida);

/* Copia em *saida o chamado que sairia agora, sem tira-lo. Devolve false se estiver vazia. */
bool triagem_ver(const Triagem *t, Chamado *saida);

/* Quantos chamados esperam. */
size_t triagem_tamanho(const Triagem *t);

/*
 * Grava os chamados em um arquivo de texto, um por linha, na ordem em que seriam atendidos:
 *   numero;prioridade;titulo
 * A triagem nao muda. Devolve false se nao conseguir abrir ou escrever o arquivo.
 */
bool triagem_salvar(const Triagem *t, const char *caminho);

/*
 * Le um arquivo gravado por triagem_salvar e devolve uma triagem nova, com os chamados entrando na ordem do arquivo.
 * Devolve NULL, sem vazar memoria, se: o arquivo nao abrir, alguma linha for invalida (campo faltando, numero ou
 * prioridade invalidos, titulo grande demais ou com ';'), ou houver mais linhas que a capacidade.
 * Um arquivo vazio gera uma triagem vazia.
 */
Triagem *triagem_carregar(const char *caminho, size_t capacidade);

#endif
