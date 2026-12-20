# Exercício 08: Estatísticas de notas

Leia notas de 0 a 10 até o fim da entrada (no terminal, `ctrl+d`) e mostre quantidade, média, menor e maior.

## Contrato das funções

```c
double media(const double notas[], int n);
double menor(const double notas[], int n);
double maior(const double notas[], int n);
```

- Recebem o vetor e a quantidade de notas usadas.
- Se `n` for 0, devolvem `-1.0`. Como nota válida vai de 0 a 10, esse valor não se confunde com um resultado.

## Requisitos

- Vetor de até 100 posições. A nota 101 é recusada.
- Nota fora de 0 a 10, ou texto que não é número: mostrar `Nota invalida.` e encerrar com código 1.
- Nenhuma nota: mostrar `Nenhuma nota informada.`
- Testar as funções com `assert`: vetor vazio, um elemento e vários elementos.

## Exemplo

Entrada: `7 8.5 10`

```
Quantidade: 3
Media: 8.50
Menor: 7.00
Maior: 10.00
```

## Compilar e testar

```bash
clang -std=c17 -Wall -Wextra -Wpedantic -g main.c -o notas
```

```bash
make test
```
