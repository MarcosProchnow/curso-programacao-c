#ifndef RECURSAO_H
#define RECURSAO_H

/*
 * Devolve base elevada a expoente, por exponenciacao rapida:
 * recursiva, com cerca de log2(expoente) chamadas (nao expoente chamadas).
 *
 * Convencao: qualquer base elevada a 0 vale 1 (inclusive 0 elevado a 0).
 * Bases negativas funcionam. O chamador garante que o resultado cabe em long long.
 */
long long potencia(long long base, unsigned expoente);

/* Chamada a cada movimento: qual disco (1 e o menor), de que pino, para que pino. */
typedef void (*Movimento)(unsigned disco, char origem, char destino);

/*
 * Resolve a Torre de Hanoi com 'discos' discos, de 'origem' para 'destino',
 * usando 'auxiliar' como pino de apoio. Recursiva.
 *
 * Chama 'mover' a cada movimento, na ordem em que acontecem (mover pode ser NULL:
 * nesse caso so conta). Devolve quantos movimentos foram feitos.
 */
unsigned long hanoi(unsigned discos, char origem, char destino, char auxiliar, Movimento mover);

#endif
