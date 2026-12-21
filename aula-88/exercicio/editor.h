#ifndef EDITOR_H
#define EDITOR_H

#include <stdbool.h>
#include <stddef.h>

#define TRECHO_MAX 64 /* cada escrita tem ate 63 caracteres, mais o '\0' */

typedef struct Editor Editor;

/* Cria um editor com o documento vazio. Devolve NULL se faltar memoria. */
Editor *editor_criar(void);

/* Libera o editor e tudo o que ele guarda. Aceita NULL. */
void editor_liberar(Editor *e);

/*
 * Acrescenta o texto ao fim do documento. Depois de uma escrita nova, nao ha mais nada para refazer.
 * Devolve false, sem alterar nada, se texto for NULL, vazio, ou tiver TRECHO_MAX caracteres ou mais,
 * ou se faltar memoria.
 */
bool editor_escrever(Editor *e, const char *texto);

/* Desfaz a ultima escrita que ainda vale. Devolve false se nao ha nada para desfazer. */
bool editor_desfazer(Editor *e);

/* Refaz a ultima escrita desfeita. Devolve false se nao ha nada para refazer. */
bool editor_refazer(Editor *e);

/* Texto atual do documento: nunca NULL (documento vazio e ""). Vale ate a proxima chamada que altere o editor. */
const char *editor_texto(const Editor *e);

#endif
