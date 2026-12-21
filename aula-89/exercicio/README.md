# Exercício 18: Simulador de atendimento

Implemente em `atendimento.c` uma fila de clientes e a simulação de um guichê. O cabeçalho `atendimento.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- A fila preserva a **ordem de chegada**: o primeiro a entrar é o primeiro a sair, mesmo depois de a fila dar a volta no vetor.
- `fila_entrar` recusa o cliente, sem alterar nada, quando a fila está cheia. `fila_sair` devolve `false` com a fila vazia.
- `atendimento_relatorio` esvazia a fila e escreve uma linha por cliente, mais o resumo. O formato está descrito em `atendimento.h` e os testes conferem o texto inteiro.
- Se o relatório não couber no buffer, devolve `false` e não escreve além do limite.
- **Justifique** a estrutura escolhida no comentário do topo de `atendimento.c`.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
