# Exercício 23: Projeto final, etapa 2: atendimento por prioridade

Na etapa 1 você fez o cadastro. Agora nasce o **atendimento**: a fila de espera, em que o chamado mais urgente sai primeiro, e o **histórico** de quem já foi atendido. Implemente em `atendimento.c` as funções declaradas em `atendimento.h`. Os arquivos `chamado.h`, `chamado.c`, `cadastro.h`, `atendimento.h` e os testes `testes.c` não devem mudar.

**Antes de compilar:** esta etapa usa o `cadastro.c` da etapa 1. Se ele não estiver nesta pasta, copie para cá o seu, do exercício 22. Se você não fez a etapa 1, pegue o arquivo em `livro/gabarito/22`, no repositório do curso.

## Contrato

- `atendimento_entrar` guarda uma **cópia** do chamado na fila. Recusa, **sem alterar nada**, o chamado inválido. A fila não tem limite de tamanho: ela cresce. Números repetidos são problema do cadastro, não deste módulo.
- `atendimento_proximo` tira o chamado mais urgente (prioridade 1 antes de 2, e assim por diante) e o acrescenta ao **histórico**, no fim. Com a **mesma prioridade, sai primeiro quem entrou primeiro**, também depois de a fila ser esvaziada e reutilizada. Se a fila estiver vazia, devolve `false` sem mudar nada.
- `atendimento_ver` mostra o próximo sem tirá-lo.
- `atendimento_listar_espera` visita os chamados em espera **na ordem em que seriam atendidos**, sem mudar a fila. `atendimento_listar_historico` visita os atendidos na ordem do atendimento.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.
- **Justifique** as estruturas escolhidas no comentário do topo de `atendimento.c`.

A fila de prioridade do exercício 20 é a base desta etapa. Na etapa 3, o sistema junta cadastro e atendimento e grava tudo em arquivo.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
