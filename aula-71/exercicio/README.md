# Exercício 14: Carregar arquivo de tamanho desconhecido

Implemente em `arquivo.c` a função `carregar_arquivo`, que lê um arquivo inteiro para a memória, sem saber o tamanho de antemão. O cabeçalho `arquivo.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Abre o arquivo em modo binário e lê todos os bytes, sem interpretar acentos nem parar em um byte zero.
- O bloco devolvido fica no heap e tem um `'\0'` extra depois do último byte.
- `*tamanho` recebe quantos bytes foram lidos (sem contar o `'\0'`).
- O bloco cresce enquanto o arquivo não terminar: `realloc` com ponteiro temporário.
- Arquivo vazio: devolve um bloco válido e `*tamanho` igual a 0.
- Arquivo que não abre, ou erro de leitura (`ferror`): devolve `NULL`, `*tamanho` vale 0 e nada fica alocado nem aberto.
- Quem chama é dono do bloco e deve chamar `free`.

## Compilar e testar

```bash
clang -std=c17 -Wall -Wextra -Wpedantic -g -c arquivo.c
```

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
