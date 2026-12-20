# Exercício 12: Controle de estoque em módulos

O `main.c` lê comandos do teclado (`cadastrar`, `entrada`, `saida`, `listar` e `total`) e guarda o estoque no arquivo `estoque.dat`. Falta criar o módulo `estoque`: o cabeçalho `estoque.h`, o código `estoque.c` e as regras do `Makefile`.

## O que o `estoque.h` deve ter

- Guardas de inclusão.
- As constantes `MAX_PRODUTOS` (100) e `TAM_NOME` (31).
- O tipo `Produto`, uma `struct` com `int codigo`, `char nome[TAM_NOME]`, `int quantidade` e `double preco`.
- As declarações:

```c
int cadastrar(Produto lista[], int n, Produto novo);
int entrada(Produto lista[], int n, int codigo, int qtd);
int saida(Produto lista[], int n, int codigo, int qtd);
double valor_total(const Produto lista[], int n);
int salvar_estoque(const char caminho[], const Produto lista[], int n);
int carregar_estoque(const char caminho[], Produto lista[], int max);
```

## Contrato das funções

- `cadastrar`: acrescenta `novo` ao fim da lista e devolve a nova quantidade. Recusa (devolve `n`) código repetido, nome vazio, quantidade negativa, preço negativo ou lista cheia.
- `entrada`: soma `qtd` à quantidade do produto. Devolve 1 se deu certo; 0 se o código não existe ou `qtd` não é positiva.
- `saida`: subtrai `qtd`. Devolve 1 se deu certo; 0 se o código não existe, `qtd` não é positiva ou o estoque não tem essa quantidade. A quantidade nunca fica negativa.
- `valor_total`: soma `quantidade * preco` de todos os produtos.
- `salvar_estoque`: grava a lista em um arquivo binário, com `fwrite`. Devolve 1 se gravou tudo e 0 se não conseguiu.
- `carregar_estoque`: lê o arquivo binário com `fread` e devolve quantos produtos leu, até `max`. Arquivo ausente: devolve 0.

## Entregas

1. `estoque.h` e `estoque.c` com `cadastrar`, `entrada`, `saida` e `valor_total`
2. `salvar_estoque` e `carregar_estoque`
3. As regras do `Makefile`, com compilação separada

Rode `make test` depois de cada entrega.

## Compilar, testar e usar

```bash
make test
```

```bash
make estoque && ./estoque
```

Depois de mudar só o `estoque.c`, um novo `make estoque` deve recompilar apenas o que mudou.
