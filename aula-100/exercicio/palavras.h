#ifndef PALAVRAS_H
#define PALAVRAS_H

#include <stdbool.h>
#include <stddef.h>

#define PALAVRA_MAX 32 /* palavra com ate 31 bytes, mais o '\0' */

typedef struct Contador Contador;

/* Cria um contador vazio. Devolve NULL se faltar memoria. */
Contador *contador_criar(void);

/* Libera o contador. Aceita NULL. */
void contador_liberar(Contador *c);

/*
 * Le o texto e conta as palavras, somando ao que ja foi contado.
 * Regras:
 * - uma palavra e uma sequencia de letras: 'A' a 'Z', 'a' a 'z' e qualquer byte acima de 127
 *   (assim, as letras acentuadas do UTF-8 contam como letras);
 * - qualquer outro byte (espaco, pontuacao, digito, quebra de linha) separa as palavras;
 * - so as letras 'A' a 'Z' viram minusculas: "Casa" e "CASA" sao a mesma palavra, mas "Água" e "água"
 *   sao palavras diferentes (os bytes acima de 127 nao mudam);
 * - palavra com PALAVRA_MAX bytes ou mais e ignorada: nao conta em nada.
 * Devolve false se 'c' ou 'texto' for NULL ou se faltar memoria.
 */
bool contador_adicionar_texto(Contador *c, const char *texto);

/* Quantas palavras foram contadas, com repeticoes. */
size_t contador_total(const Contador *c);

/* Quantas palavras diferentes foram contadas. */
size_t contador_distintas(const Contador *c);

/* Quantas vezes a palavra apareceu. A palavra deve ser dada ja em minusculas. Devolve 0 se nao existe ou se for NULL. */
size_t contador_de(const Contador *c, const char *palavra);

/*
 * Escreve em 'saida' (com '\0') as 'n' palavras mais frequentes (ou todas, se houver menos), uma por linha:
 *   gato: 4
 * da mais para a menos frequente; com a mesma contagem, em ordem alfabetica (strcmp).
 * Devolve false se nao couber em 'max' bytes; nesse caso nao escreve alem de 'max'.
 */
bool contador_relatorio(const Contador *c, size_t n, char *saida, size_t max);

#endif
