#ifndef ARQUIVO_H
#define ARQUIVO_H

#include <stddef.h>

/*
 * Le o arquivo inteiro, em modo binario, para um bloco do heap.
 * O bloco tem um '\0' extra depois do ultimo byte, para poder ser usado como texto.
 *
 * Devolve o bloco e grava em *tamanho quantos bytes foram lidos (sem contar o '\0').
 * Quem chama e o dono do bloco e deve liberar com free.
 *
 * Arquivo vazio: devolve um bloco valido, com *tamanho igual a 0.
 * Falha ao abrir ou ao ler: devolve NULL, *tamanho vale 0 e nada fica alocado.
 */
char *carregar_arquivo(const char *caminho, size_t *tamanho);

#endif
