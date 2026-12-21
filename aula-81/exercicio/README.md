# Exercício 16: Ranking com busca e ordenação

Implemente em `ranking.c` um ranking de jogadores lido de um arquivo de texto. O cabeçalho `ranking.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- `ranking_carregar` lê linhas no formato `nome;pontos` e devolve `false` (com `*n` igual a 0) em qualquer arquivo ou linha inválida, ou com mais jogadores que o máximo.
- `ranking_ordenar` ordena do maior para o menor número de pontos. Empate: ordem alfabética do nome. Use `qsort` com um comparador seu.
- `ranking_posicao` devolve a posição a partir de 1. Empatados dividem a posição: 1, 1, 3.
- **Justifique** a escolha dos algoritmos no comentário do topo de `ranking.c`: por que `qsort` para ordenar, e por que uma busca linear (e não binária) para achar um nome em um vetor ordenado por pontos.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
