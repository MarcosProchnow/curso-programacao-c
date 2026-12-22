# Exercício 22: Projeto final, etapa 1: cadastro e busca por número

Esta é a primeira de três etapas do sistema de chamados de suporte. Aqui nasce o **cadastro**: guardar chamados e achar um pelo número, rápido. Implemente em `cadastro.c` as funções declaradas em `cadastro.h`. Os arquivos `chamado.h`, `chamado.c`, `cadastro.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Cada chamado tem **número** (maior que zero), **prioridade** (1 é a mais urgente, 5 a menos urgente) e **título**. `chamado_valido` já diz o que é válido.
- `cadastro_inserir` guarda uma **cópia** do chamado. Recusa, **sem alterar nada**, o chamado inválido e o número que já existe.
- `cadastro_buscar` devolve o chamado pelo número, ou `NULL` se não existir. Deve ser rápida: use uma **tabela hash com encadeamento**.
- `cadastro_remover` tira o chamado pelo número e devolve `false` se ele não existir. O número liberado pode ser usado de novo.
- `cadastro_percorrer` visita cada chamado uma vez, em qualquer ordem.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.
- **Justifique** a estrutura escolhida no comentário do topo de `cadastro.c`.

Na etapa 2 você guarda a fila de atendimento; na etapa 3, grava tudo em arquivo.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
