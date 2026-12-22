# Exercício 24: Projeto final, etapa 3: persistência, testes e documentação

Última etapa. O cadastro (etapa 1) e o atendimento (etapa 2) já funcionam. Falta juntá-los em um **sistema** que **grava em arquivo e recarrega sem perda**, e deixar o projeto pronto para outra pessoa usar. Implemente em `sistema.c` as funções de `sistema.h`. Os arquivos `chamado.*`, `cadastro.h`, `atendimento.h`, `sistema.h`, `main.c` e `testes.c` não devem mudar.

**Antes de compilar:** esta etapa usa o `cadastro.c` da etapa 1 e o `atendimento.c` da etapa 2. Se eles não estiverem nesta pasta, copie para cá os seus, dos exercícios 22 e 23. Se você não fez essas etapas, pegue os arquivos em `livro/gabarito/22` e `livro/gabarito/23`, no repositório do curso.

## Contrato

- `sistema_abrir` coloca o chamado no cadastro **e** na fila, ou em nenhum dos dois. Recusa, sem alterar nada, o chamado inválido e o número repetido, mesmo que o chamado antigo já tenha sido atendido.
- `sistema_salvar` grava uma linha `situacao;numero;prioridade;titulo`, com `A` (já atendido) ou `E` (em espera). Primeiro todos os `A`, na ordem em que foram atendidos; depois todos os `E`, na ordem em que seriam atendidos. Grave em `<caminho>.tmp` e só depois renomeie, para que uma falha **nunca destrua o arquivo anterior**.
- `sistema_carregar` lê esse arquivo em um sistema **vazio**. Uma linha defeituosa é **ignorada com o número da linha** e **o restante carrega**: escreva `linha N ignorada: motivo` em `erros`. Os motivos estão descritos em `sistema.h`. Recarregar não pode mudar a ordem de atendimento, nem entre chamados de mesma prioridade.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.

## O que entregar

1. `sistema.c` passando em `make test`.
2. `testes_integracao.c` com no mínimo três cenários (veja o comentário no arquivo), passando em `make integracao`.
3. `DECISOES.md` com as suas decisões de projeto, no mínimo estas quatro, cada uma em duas ou três linhas: por que tabela hash no cadastro; por que heap, e como o empate é resolvido; por que o formato de texto com `A` antes de `E`; o que acontece com uma linha defeituosa e por quê.
4. `make chamados` gera o programa. Rode, abra alguns chamados, saia, rode de novo e confira que tudo voltou.

**Extensão (opcional):** crie `.github/workflows/testes.yml` para o GitHub Actions rodar `make test` e `make integracao` a cada push. No Linux troque `clang` por `gcc` se precisar.

## Compilar e testar

```bash
make test
```

```bash
make integracao
```

```bash
make vazamentos
```

```bash
make chamados
```

`make test` e `make integracao` usam o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`. `make limpar` apaga o que foi gerado.
