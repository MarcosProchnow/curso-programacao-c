#ifndef PASTAS_H
#define PASTAS_H

#include <stdbool.h>
#include <stddef.h>

#define NOME_MAX 32 /* nome com ate 31 caracteres, mais o '\0' */

/* Um no da arvore de pastas: pode ser uma pasta (bytes = 0) ou um arquivo (bytes > 0, sem filhos). */
typedef struct Pasta Pasta;

/*
 * Cria o no raiz. O nome deve ter de 1 a NOME_MAX - 1 caracteres e nao pode conter '/'.
 * 'bytes' nao pode ser negativo. Devolve NULL se algum valor for invalido ou faltar memoria.
 */
Pasta *pasta_criar(const char *nome, long bytes);

/* Libera o no e tudo o que ha abaixo dele (filhos, netos...). Aceita NULL. Use em uma raiz; para tirar um no de dentro da arvore, use pasta_remover. */
void pasta_liberar(Pasta *p);

/*
 * Cria um filho de 'pai' e o coloca DEPOIS dos filhos que ja existem (a ordem de insercao e a ordem de exibicao).
 * Devolve o novo no, ou NULL se: os valores forem invalidos (como em pasta_criar), 'pai' for NULL,
 * ja existir um filho de 'pai' com o mesmo nome, ou faltar memoria. Nesses casos nada muda.
 */
Pasta *pasta_adicionar(Pasta *pai, const char *nome, long bytes);

/*
 * Acha um no pelo caminho completo, com os nomes separados por '/', comecando pelo nome da raiz:
 *   pasta_achar(raiz, "projeto/docs/manual.md")
 * Devolve NULL se o caminho nao existir, se for vazio, ou se tiver nome vazio ("a//b", "a/").
 */
Pasta *pasta_achar(Pasta *raiz, const char *caminho);

/* Escreve em 'saida' (com '\0') o caminho completo do no, como "projeto/docs/manual.md". Devolve false se nao couber em 'max' bytes; nesse caso nao escreve alem de 'max'. */
bool pasta_caminho(const Pasta *p, char *saida, size_t max);

/* Soma dos bytes do no e de todos os seus descendentes. NULL vale 0. */
long pasta_total(const Pasta *p);

/*
 * Escreve em 'saida' a arvore, um no por linha, na ordem de insercao (o pai antes dos filhos):
 * dois espacos de recuo por nivel, o nome, ": " e o total do no, e uma quebra de linha:
 *   projeto: 7450
 *     src: 2000
 *       main.c: 1200
 * Devolve false se nao couber em 'max' bytes; nesse caso nao escreve alem de 'max'.
 */
bool pasta_relatorio(const Pasta *raiz, char *saida, size_t max);

/*
 * Remove do 'pai' o filho de nome 'nome', com tudo o que ha abaixo dele, e libera a memoria.
 * Devolve false se 'pai' for NULL ou nao existir esse filho.
 */
bool pasta_remover(Pasta *pai, const char *nome);

#endif
