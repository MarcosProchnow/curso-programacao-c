# Exercício 02: Conversor de unidades

Escreva em `main.c` um programa que leia uma distância em quilômetros (número real) e mostre o valor em metros e em milhas, cada um com duas casas decimais.

Use 1 milha = 1 / 0,621371 km, ou seja, 1 km = 0,621371 milhas.

## Exemplo

Entrada:

```
5
```

Saída:

```
Metros: 5000.00
Milhas: 3.11
```

## Requisitos

- Leia o valor com `scanf` e guarde em uma variável `double`.
- Mostre exatamente os textos do exemplo, com ponto decimal e duas casas.
- Guarde o fator de conversão em uma constante.
- Compile sem nenhum aviso.
- A validação de entrada inválida (por exemplo, texto no lugar de número) será acrescentada no módulo 3.

## Compilar e testar

```bash
make test
```

São três casos de teste, em `testes/`. Se aparecer `ok` no final, a entrega está correta.
