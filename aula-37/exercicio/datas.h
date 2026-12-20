#ifndef DATAS_H
#define DATAS_H

/* Devolve 1 se o ano for bissexto e 0 caso contrario. */
int ano_bissexto(int ano);

/* Devolve quantos dias o mes tem no ano. Se o mes nao estiver entre 1 e 12, devolve 0. */
int dias_no_mes(int mes, int ano);

/* Devolve 1 se dia, mes e ano formam uma data real e 0 caso contrario. O ano precisa ser maior ou igual a 1. */
int data_valida(int dia, int mes, int ano);

#endif
