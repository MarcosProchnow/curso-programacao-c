# Exercício 19: Árvore de pastas

Implemente em `pastas.c` uma árvore de pastas e arquivos em memória, com dados fictícios. O cabeçalho `pastas.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Cada nó tem um **nome** (1 a 31 caracteres, sem `/`) e um número de **bytes** (zero ou mais). Uma pasta tem bytes zero; um arquivo tem bytes e nenhum filho.
- `pasta_adicionar` coloca o filho **depois** dos filhos que já existem, e recusa nomes repetidos entre irmãos, nomes inválidos e pai `NULL`, sem alterar nada.
- `pasta_achar` segue um caminho completo, como `projeto/docs/manual.md`, começando pelo nome da raiz. Caminhos vazios ou com nome vazio (`a//b`, `a/`) não existem.
- `pasta_caminho` escreve o caminho completo de um nó, de baixo para cima. Se não couber no buffer, devolve `false` e não escreve além do limite.
- `pasta_total` soma os bytes de um nó e de tudo o que há abaixo dele.
- `pasta_relatorio` escreve a árvore, uma linha por nó, com recuo de dois espaços por nível e o total de cada nó. Os testes conferem o texto inteiro.
- `pasta_remover` tira um filho, com tudo o que há abaixo dele, e libera a memória.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.
- **Justifique** a estrutura escolhida no comentário do topo de `pastas.c`.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
