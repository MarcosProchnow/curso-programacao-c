#ifndef TEXTOS_H
#define TEXTOS_H

/* Palavra: sequência de caracteres que não são espaço, tabulação nem quebra de linha. */

/* Quantidade de palavras. Espaços repetidos não criam palavras. */
int contar_palavras(const char texto[]);

/* Quantidade de letras (A a Z, a a z). Dígitos, espaços e pontuação não contam. */
int contar_letras(const char texto[]);

/* Tamanho da maior palavra; 0 se não houver palavra. */
int tamanho_maior_palavra(const char texto[]);

#endif
