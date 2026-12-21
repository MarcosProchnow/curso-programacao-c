# Exercício 20: Triagem por prioridade

Implemente em `triagem.c` uma fila de prioridade de chamados de suporte, com gravação e leitura em arquivo de texto. O cabeçalho `triagem.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Cada chamado tem número, **prioridade** (1 é a mais urgente, 5 a menos urgente) e título.
- `triagem_proximo` entrega o chamado mais urgente. Com a **mesma prioridade, sai primeiro quem entrou primeiro**, também depois de a triagem ser esvaziada e reutilizada.
- `triagem_ver` mostra o próximo chamado sem tirá-lo. Com a triagem vazia, `triagem_proximo` e `triagem_ver` devolvem `false`.
- `triagem_entrar` recusa, sem alterar nada, a triagem cheia, a prioridade fora de 1 a 5 e títulos vazios, sem terminador, ou com `;` ou quebra de linha.
- `triagem_salvar` grava uma linha `numero;prioridade;titulo` por chamado, na ordem de atendimento, **sem alterar a triagem**.
- `triagem_carregar` lê esse arquivo e devolve uma triagem nova. Se o arquivo não abrir, tiver uma linha inválida ou mais linhas que a capacidade, devolve `NULL` **sem vazar memória**.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.
- **Justifique** a estrutura escolhida no comentário do topo de `triagem.c`.

Esta fila será a base do atendimento por prioridade do projeto final.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
