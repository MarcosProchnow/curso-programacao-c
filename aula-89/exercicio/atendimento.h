#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include <stdbool.h>
#include <stddef.h>

#define NOME_MAX 32 /* nome com ate 31 caracteres, mais o '\0' */

typedef struct
{
    int senha;
    char nome[NOME_MAX];
    int chegada; /* minuto em que o cliente chegou */
    int duracao; /* minutos de atendimento */
} Cliente;

typedef struct Fila Fila;

/* Cria uma fila com espaco para 'capacidade' clientes. Devolve NULL se capacidade for 0 ou faltar memoria. */
Fila *fila_criar(size_t capacidade);

/* Libera a fila. Aceita NULL. */
void fila_liberar(Fila *f);

/* Coloca o cliente no fim da fila. Devolve false, sem alterar nada, se a fila estiver cheia. */
bool fila_entrar(Fila *f, const Cliente *c);

/* Tira o primeiro cliente da fila e o copia em *saida. Devolve false se a fila estiver vazia. */
bool fila_sair(Fila *f, Cliente *saida);

/* Quantos clientes esperam na fila. */
size_t fila_tamanho(const Fila *f);

/*
 * Simula um unico guiche que atende os clientes na ordem da fila, esvaziando a fila.
 * Cada cliente comeca a ser atendido no instante em que chegou ou quando o guiche fica livre,
 * o que for mais tarde. Escreve em 'saida' (com '\0') uma linha por cliente:
 *   Senha 2 Bia: chegou 2, atendida de 5 a 8, esperou 3
 * e, no fim, o resumo:
 *   Atendidos: 3, espera media: 1.0
 * (espera media com uma casa decimal; sem clientes, "Atendidos: 0, espera media: 0.0").
 * Devolve false se o relatorio nao couber em 'max' bytes; nesse caso nao escreve alem de 'max'.
 */
bool atendimento_relatorio(Fila *f, char *saida, size_t max);

#endif
