# Exercício 03: Divisão de conta

Escreva em `main.c` um programa que divida uma conta entre pessoas, trabalhando sempre com **centavos inteiros**, sem números reais.

A entrada traz dois inteiros: o total da conta em centavos e o número de pessoas. Cada pessoa paga o valor base (divisão inteira). A sobra, em centavos, é distribuída de um em um: uma pessoa por centavo. Por exemplo, R$ 10,00 divididos entre 3 pessoas: o valor base é R$ 3,33 e sobra 1 centavo, então 1 pessoa paga R$ 3,34 e 2 pagam R$ 3,33.

## Exemplo

Entrada:

```
1000
3
```

Saída:

```
Base: R$ 3.33
Pagam 1 centavo a mais: 1
```

## Requisitos

- Use somente tipos inteiros.
- Mostre o valor base como reais e centavos, sempre com dois dígitos de centavos (R$ 2.01, e não R$ 2.1).
- Mostre quantas pessoas pagam um centavo a mais.
- Compile sem nenhum aviso.
- Número de pessoas igual a zero será tratado no módulo 3, com condições.

## Compilar e testar

```bash
make test
```

São três casos de teste, em `testes/`. Se aparecer `ok` no final, a entrega está correta.
