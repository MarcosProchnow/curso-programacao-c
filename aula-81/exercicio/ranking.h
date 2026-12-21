#ifndef RANKING_H
#define RANKING_H

#include <stdbool.h>
#include <stddef.h>

#define NOME_MAX 32 /* nome com ate 31 caracteres, mais o '\0' */

typedef struct
{
    char nome[NOME_MAX];
    int pontos;
} Jogador;

/*
 * Le o arquivo de texto, uma linha por jogador, no formato nome;pontos
 * (por exemplo: Marta;120). Grava em v e devolve em *n quantos jogadores leu.
 *
 * Devolve false, e *n vale 0, se o arquivo nao abrir, se uma linha for invalida
 * (sem ';', nome vazio ou com 32 caracteres ou mais, pontos que nao sao um inteiro)
 * ou se houver mais de 'max' jogadores. Arquivo vazio: devolve true e *n vale 0.
 */
bool ranking_carregar(const char *caminho, Jogador *v, size_t max, size_t *n);

/*
 * Ordena do maior para o menor numero de pontos.
 * Empate: ordem alfabetica do nome (strcmp). Use qsort.
 */
void ranking_ordenar(Jogador *v, size_t n);

/*
 * Posicao do jogador em um vetor ja ordenado por ranking_ordenar, a partir de 1.
 * Empatados dividem a posicao: com pontos 90, 90, 80, as posicoes sao 1, 1 e 3.
 * Devolve 0 se o nome nao existe.
 */
size_t ranking_posicao(const Jogador *v, size_t n, const char *nome);

#endif
