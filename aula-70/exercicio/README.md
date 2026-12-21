# Exercício 13: Vetor dinâmico próprio

Implemente em `vetor.c` um vetor de inteiros que cresce sob demanda. A interface `vetor.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Começa vazio, sem memória alocada.
- Quando enche, a capacidade dobra (a primeira é 4) e os valores são preservados.
- Se `realloc` falhar, ou o tamanho pedido não couber em `size_t`, o bloco original continua válido e a função devolve `false`.
- Índice inválido: a função devolve `false` e não altera nada.
- `vetor_liberar` libera a memória e deixa o vetor pronto para uso.
- Quem chama é dono do `Vetor` e deve chamar `vetor_liberar`.

## Compilar e testar

```bash
clang -std=c17 -Wall -Wextra -Wpedantic -g -c vetor.c
```

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind ./testes_leaks`.
