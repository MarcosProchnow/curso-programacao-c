#ifndef CADASTRO_H
#define CADASTRO_H

#include <stdbool.h>
#include <stddef.h>

#include "chamado.h"

typedef struct Cadastro Cadastro;

/* Cria um cadastro vazio. Devolve NULL se faltar memoria. */
Cadastro *cadastro_criar(void);

/* Libera o cadastro e todos os chamados guardados nele. Aceita NULL. */
void cadastro_liberar(Cadastro *cad);

/*
 * Guarda uma COPIA do chamado. Devolve false, sem alterar nada, se o chamado for invalido (chamado_valido),
 * se ja existir um chamado com o mesmo numero ou se faltar memoria.
 */
bool cadastro_inserir(Cadastro *cad, const Chamado *c);

/*
 * Devolve o chamado com esse numero, ou NULL se nao existir. O ponteiro vale ate o chamado ser removido
 * ou o cadastro ser liberado.
 */
const Chamado *cadastro_buscar(const Cadastro *cad, int numero);

/* Remove o chamado com esse numero. Devolve false se ele nao existir. */
bool cadastro_remover(Cadastro *cad, int numero);

/* Quantos chamados estao guardados. */
size_t cadastro_tamanho(const Cadastro *cad);

/*
 * Chama visita(chamado, contexto) uma vez para cada chamado guardado, em ordem QUALQUER.
 * A funcao visita nao deve inserir nem remover chamados durante a visita.
 */
void cadastro_percorrer(const Cadastro *cad, void (*visita)(const Chamado *c, void *contexto), void *contexto);

#endif
