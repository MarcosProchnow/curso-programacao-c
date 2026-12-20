# Exercício 11: Agenda de contatos persistente

O `main.c` mostra um menu (adicionar, buscar, listar e sair) e guarda os contatos no arquivo `agenda.txt`. Falta escrever, em `agenda.c`, as quatro funções que ele usa.

## Contrato das funções (`agenda.h`)

```c
int adicionar(Contato lista[], int n, Contato novo);
int buscar(const Contato lista[], int n, const char nome[]);
int salvar(const char caminho[], const Contato lista[], int n);
int carregar(const char caminho[], Contato lista[], int max);
```

- `Contato` é uma `struct` com `nome` e `telefone`. A agenda guarda no máximo `MAX_CONTATOS` contatos.
- `adicionar`: coloca `novo` no fim da lista e devolve a nova quantidade. Se a lista estiver cheia ou o nome for vazio, não adiciona e devolve `n`.
- `buscar`: devolve o índice do contato com esse nome, ou -1 se não existir.
- `salvar`: grava um contato por linha, no formato `nome;telefone`. Devolve 1 se deu certo e 0 se não conseguiu abrir o arquivo.
- `carregar`: lê o arquivo e devolve quantos contatos foram lidos, até `max`. Se o arquivo não existir, devolve 0 (agenda vazia). Linhas corrompidas (sem `;`, com nome vazio ou telefone vazio) são ignoradas, sem travar.

## Entregas

1. `adicionar` e `buscar`
2. `salvar`
3. `carregar`

Faça uma entrega por vez e rode `make test` depois de cada uma.

## Compilar, testar e usar

```bash
make test
```

```bash
make agenda && ./agenda
```

Adicione um contato, saia com a opção 0 e rode o programa de novo: o contato deve continuar na agenda.
