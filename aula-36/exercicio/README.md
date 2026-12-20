# Exercício 06: Biblioteca de funções numéricas

Implemente em `numeros.c` três funções declaradas em `numeros.h`. O cabeçalho e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- `eh_primo(n)`: devolve 1 se `n` for primo e 0 caso contrário. Os números 0, 1 e os negativos não são primos.
- `mdc(a, b)`: devolve o maior divisor comum de `a` e `b`, sempre positivo. Aceita números negativos. `mdc(0, 9)` é 9 e `mdc(0, 0)` é 0.
- `soma_divisores(n)`: devolve a soma dos divisores positivos de `n`, incluindo 1 e o próprio `n`. Para `n` menor ou igual a 0, devolve 0.

## Requisitos

- Cada função é uma função separada, sem `printf` e sem `scanf`.
- Compile sem nenhum aviso.

## Compilar e testar

```bash
make test
```

Se aparecer `ok` no final, a entrega está correta. Se um `assert` falhar, a mensagem mostra a linha do teste que não passou.
