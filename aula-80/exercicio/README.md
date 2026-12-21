# Exercício 15: Potência rápida (extensão: Torre de Hanói)

Implemente em `recursao.c` a função `potencia`, usando recursão. O cabeçalho `recursao.h` e os testes `testes_potencia.c` e `testes_hanoi.c` já estão prontos e não devem mudar. Depois, na extensão, escreva também a função `hanoi`, no mesmo arquivo.

## Contrato da potência

- `potencia(base, expoente)` devolve `base` elevada a `expoente`.
- Expoente 0 vale 1, para qualquer base (inclusive 0).
- Exponenciação rápida: `base^e = (base^(e/2))^2`, e, se `e` for ímpar, ainda se multiplica por `base`.
- A função faz cerca de `log2(e)` chamadas recursivas. Os testes usam um expoente de 4 bilhões: uma versão com `e` chamadas estoura a pilha.
- Bases negativas funcionam.

## Extensão: Torre de Hanói

- `hanoi(discos, origem, destino, auxiliar, mover)` resolve o jogo, de forma recursiva, e devolve quantos movimentos fez.
- Chama `mover(disco, de, para)` a cada movimento, na ordem. `mover` pode ser `NULL`: nesse caso, só conta.
- Os testes conferem o critério próprio da extensão: o número de movimentos é `2^n - 1`, e cada movimento é legal.

## Compilar e testar

```bash
make test
```

```bash
make hanoi
```

Os dois usam o AddressSanitizer e o UBSan. Nenhum aviso de compilação é aceito.
