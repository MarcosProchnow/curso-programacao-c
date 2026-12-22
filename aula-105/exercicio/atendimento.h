#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include <stdbool.h>
#include <stddef.h>

#include "chamado.h"

typedef struct Atendimento Atendimento;

/* Cria um atendimento vazio, sem limite de chamados esperando. Devolve NULL se faltar memoria. */
Atendimento *atendimento_criar(void);

/* Libera o atendimento, a fila de espera e o historico. Aceita NULL. */
void atendimento_liberar(Atendimento *a);

/*
 * Coloca uma COPIA do chamado na fila de espera. Devolve false, sem alterar nada, se o chamado for invalido
 * (chamado_valido) ou se faltar memoria. Este modulo NAO confere numeros repetidos: isso e do cadastro.
 */
bool atendimento_entrar(Atendimento *a, const Chamado *c);

/*
 * Tira da fila o chamado mais urgente (menor prioridade), copia em *saida (que pode ser NULL) e o registra no
 * historico, no fim. Com a mesma prioridade, sai primeiro quem ENTROU primeiro, tambem depois de a fila
 * ser esvaziada e reutilizada. Devolve false, sem alterar nada, se a fila estiver vazia ou faltar memoria.
 */
bool atendimento_proximo(Atendimento *a, Chamado *saida);

/* Copia em *saida o chamado que sairia agora, sem tira-lo. Devolve false se a fila estiver vazia. */
bool atendimento_ver(const Atendimento *a, Chamado *saida);

/* Quantos chamados esperam. */
size_t atendimento_esperando(const Atendimento *a);

/* Quantos chamados ja foram atendidos (tamanho do historico). */
size_t atendimento_atendidos(const Atendimento *a);

/*
 * Chama visita(chamado, contexto) para cada chamado em espera, NA ORDEM em que seriam atendidos.
 * A fila nao muda. Devolve false, sem visitar ninguem, se faltar memoria.
 */
bool atendimento_listar_espera(const Atendimento *a, void (*visita)(const Chamado *c, void *contexto), void *contexto);

/* Chama visita(chamado, contexto) para cada chamado ja atendido, na ordem em que foram atendidos. */
void atendimento_listar_historico(const Atendimento *a, void (*visita)(const Chamado *c, void *contexto), void *contexto);

#endif
