#ifndef SISTEMA_H
#define SISTEMA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "chamado.h"

/* O sistema junta o cadastro (busca por numero) e o atendimento (fila por prioridade e historico). */
typedef struct Sistema Sistema;

/* Cria um sistema vazio. Devolve NULL se faltar memoria. */
Sistema *sistema_criar(void);

/* Libera tudo. Aceita NULL. */
void sistema_liberar(Sistema *s);

/*
 * Abre um chamado: ele entra no cadastro E na fila de espera, ou em nenhum dos dois. Devolve false, sem alterar
 * nada, se o chamado for invalido, se o numero ja existir (mesmo que o chamado antigo ja tenha sido atendido)
 * ou se faltar memoria.
 */
bool sistema_abrir(Sistema *s, const Chamado *c);

/* Busca pelo numero, em chamados esperando ou ja atendidos. Devolve NULL se nao existir. */
const Chamado *sistema_buscar(const Sistema *s, int numero);

/* Atende o chamado mais urgente (mesma prioridade: o mais antigo). Copia em *saida (pode ser NULL). false se nao ha ninguem. */
bool sistema_atender(Sistema *s, Chamado *saida);

size_t sistema_esperando(const Sistema *s);
size_t sistema_atendidos(const Sistema *s);

/* Visita os chamados em espera na ordem de atendimento (false se faltar memoria) e os atendidos na ordem em que sairam. */
bool sistema_listar_espera(const Sistema *s, void (*visita)(const Chamado *c, void *contexto), void *contexto);
void sistema_listar_historico(const Sistema *s, void (*visita)(const Chamado *c, void *contexto), void *contexto);

/*
 * Grava o sistema em um arquivo de texto, uma linha por chamado:
 *   situacao;numero;prioridade;titulo
 * em que situacao e 'A' (ja atendido) ou 'E' (em espera). Primeiro vem todos os 'A', na ordem em que foram
 * atendidos; depois todos os 'E', na ordem em que seriam atendidos. O sistema nao muda.
 * O arquivo e gravado em "<caminho>.tmp" e so depois renomeado: se algo falhar, o arquivo anterior fica intacto.
 * Devolve false se nao conseguir gravar.
 */
bool sistema_salvar(const Sistema *s, const char *caminho);

/*
 * Le um arquivo gravado por sistema_salvar e carrega no sistema, que PRECISA estar vazio.
 * Linha invalida e ignorada e o restante carrega. Sao invalidas: linha com mais de 255 caracteres, campos faltando,
 * situacao diferente de A e E, numero ou prioridade invalidos, titulo invalido ou grande demais, numero que ja
 * foi carregado e linha 'A' depois de uma linha 'E'.
 * Para cada linha ignorada escreve em 'erros' (se nao for NULL): "linha N ignorada: motivo". Se 'ignoradas' nao
 * for NULL, recebe quantas linhas foram ignoradas. Um arquivo vazio carrega zero chamados.
 * Devolve false se o arquivo nao abrir, se der erro de leitura (confira com ferror antes do fclose), se o sistema
 * nao estiver vazio ou se faltar memoria. Se o arquivo nao abrir, deixe errno como fopen deixou: main so comeca
 * vazio quando errno e ENOENT (arquivo ausente).
 */
bool sistema_carregar(Sistema *s, const char *caminho, FILE *erros, size_t *ignoradas);

#endif
