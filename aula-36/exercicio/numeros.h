#ifndef NUMEROS_H
#define NUMEROS_H

/* Devolve 1 se n for primo e 0 caso contrario. 0, 1 e negativos nao sao primos. */
int eh_primo(int n);

/* Devolve o maior divisor comum de a e b, sempre positivo. Aceita negativos. mdc(0, 0) devolve 0. */
int mdc(int a, int b);

/* Devolve a soma dos divisores positivos de n, incluindo 1 e o proprio n. Para n menor ou igual a 0, devolve 0. */
int soma_divisores(int n);

#endif
