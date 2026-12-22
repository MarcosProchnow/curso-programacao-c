# Código do livro Programação em C do Zero

Os programas do livro, separados por capítulo. São os mesmos do texto. Digite cada um primeiro e use esta pasta para comparar.

Para baixar tudo, abra a página inicial do repositório e clique em **Code** e em **Download ZIP**.

## Compilar e executar

Entre na pasta do capítulo e troque `ola` pelo nome do programa:

```bash
cd capitulo-01
clang -std=c17 -Wall -Wextra -Wpedantic -g ola.c -o ola
./ola
```

Dois exemplos têm vários arquivos. O módulo `contador` tem Makefile: entre em `capitulo-06/contador`, rode `make` e depois `./programa`, ou `make test`. O módulo `pilha` é compilado com um comando só: entre em `capitulo-09/pilha` e rode `clang -std=c17 -Wall -Wextra -Wpedantic -g main.c pilha.c -o programa`.

Na lista de programas, a coluna "Digite" mostra a entrada usada no livro, um valor por linha. O `eco.c`, do apêndice, recebe argumentos: rode `./eco um dois`.

## Enunciados e testes dos exercícios

Cada pasta abaixo traz o enunciado completo, com o formato exato da saída, e os testes. Copie a pasta, escreva a sua solução na cópia e rode `make test`.

| Exercício | Assunto | Pasta |
|---|---|---|
| 1 | cartão de apresentação | [`aula-07/exercicio`](../aula-07/exercicio/README.md) |
| 2 | conversor de unidades | [`aula-16/exercicio`](../aula-16/exercicio/README.md) |
| 3 | divisão de conta | [`aula-17/exercicio`](../aula-17/exercicio/README.md) |
| 4 | calculadora com menu | [`aula-27/exercicio`](../aula-27/exercicio/README.md) |
| 5 | jogo de adivinhação | [`aula-28/exercicio`](../aula-28/exercicio/README.md) |
| 6 | biblioteca numérica | [`aula-36/exercicio`](../aula-36/exercicio/README.md) |
| 7 | validador de datas | [`aula-37/exercicio`](../aula-37/exercicio/README.md) |
| 8 | estatísticas de notas | [`aula-46/exercicio`](../aula-46/exercicio/README.md) |
| 9 | jogo da velha | [`aula-47/exercicio`](../aula-47/exercicio/README.md) |
| 10 | analisador de texto | [`aula-48/exercicio`](../aula-48/exercicio/README.md) |
| 11 | agenda persistente | [`aula-58/exercicio`](../aula-58/exercicio/README.md) |
| 12 | estoque em módulos | [`aula-59/exercicio`](../aula-59/exercicio/README.md) |
| 13 | vetor dinâmico próprio | [`aula-70/exercicio`](../aula-70/exercicio/README.md) |
| 14 | arquivo de tamanho desconhecido | [`aula-71/exercicio`](../aula-71/exercicio/README.md) |
| 15 | potência rápida | [`aula-80/exercicio`](../aula-80/exercicio/README.md) |
| 16 | ranking | [`aula-81/exercicio`](../aula-81/exercicio/README.md) |
| 17 | desfazer e refazer | [`aula-88/exercicio`](../aula-88/exercicio/README.md) |
| 18 | simulador de atendimento | [`aula-89/exercicio`](../aula-89/exercicio/README.md) |
| 19 | árvore de pastas | [`aula-98/exercicio`](../aula-98/exercicio/README.md) |
| 20 | triagem por prioridade | [`aula-99/exercicio`](../aula-99/exercicio/README.md) |
| 21 | frequência de palavras | [`aula-100/exercicio`](../aula-100/exercicio/README.md) |
| 22 | cadastro e busca | [`aula-103/exercicio`](../aula-103/exercicio/README.md) |
| 23 | atendimento por prioridade | [`aula-104/exercicio`](../aula-104/exercicio/README.md) |
| 24 | persistência, testes e documentação | [`aula-105/exercicio`](../aula-105/exercicio/README.md) |

Os testes seguem o enunciado da pasta, que é mais detalhado que o do livro. Atenção a estes:

- **Exercício 1:** use primeiro os dados do enunciado da pasta. Depois que o teste passar, troque pelos seus.
- **Exercícios 23 e 24:** eles continuam o 22. Antes de compilar, copie os seus arquivos para a pasta `exercicio`: no 23, o `cadastro.c`; no 24, o `cadastro.c` e o `atendimento.c`. Se não fez as etapas anteriores, pegue esses arquivos no gabarito.

## Desafios rápidos

Os desafios do fim de cada capítulo não têm testes. O código das respostas está na pasta [`desafios/`](desafios).

## Gabarito

A pasta [`gabarito/`](gabarito) traz uma solução para cada exercício, na subpasta com o número dele. Ela é uma das respostas possíveis. Tente resolver antes, rode os testes e só então compare. O livro explica as decisões de cada solução.

Para testar uma solução do gabarito, copie os arquivos dela para a pasta do exercício e rode `make test`. Para testar todas de uma vez, a partir da pasta inicial do repositório:

```bash
bash livro/gabarito/testar.sh .
```

## Programas

### Capítulo 1. Ambiente, Git e primeiro programa

| Arquivo | Seção | Digite |
|---|---|---|
| [`ola.c`](capitulo-01/ola.c) | 1.3 O primeiro programa |  |
| [`comentario.c`](capitulo-01/comentario.c) | 1.3 O primeiro programa |  |

### Capítulo 2. Fundamentos da linguagem

| Arquivo | Seção | Digite |
|---|---|---|
| [`variaveis.c`](capitulo-02/variaveis.c) | 2.1 Variáveis |  |
| [`limites.c`](capitulo-02/limites.c) | 2.2 Constantes e limites |  |
| [`ler.c`](capitulo-02/ler.c) | 2.4 scanf | `4`, `2.5` |
| [`divisao.c`](capitulo-02/divisao.c) | 2.5 Operadores |  |
| [`conversao.c`](capitulo-02/conversao.c) | 2.6 Conversões |  |
| [`reais.c`](capitulo-02/reais.c) | 2.6 Conversões |  |
| [`teste.c`](capitulo-02/teste.c) | 2.7 Testar automaticamente |  |

### Capítulo 3. Controle de fluxo

| Arquivo | Seção | Digite |
|---|---|---|
| [`nota.c`](capitulo-03/nota.c) | 3.1 if e else | `6.5` |
| [`logico.c`](capitulo-03/logico.c) | 3.2 Operadores lógicos |  |
| [`logico2.c`](capitulo-03/logico2.c) | 3.2 Operadores lógicos |  |
| [`menu.c`](capitulo-03/menu.c) | 3.3 switch | `2` |
| [`soma.c`](capitulo-03/soma.c) | 3.4 while e do while | `5`, `8`, `2`, `0` |
| [`validar.c`](capitulo-03/validar.c) | 3.5 Validar a entrada | `abc`, `15`, `4` |
| [`lacos.c`](capitulo-03/lacos.c) | 3.6 for, break e continue |  |
| [`repetir.c`](capitulo-03/repetir.c) | 3.6 for, break e continue | `1`, `1`, `7`, `0` |

### Capítulo 4. Funções

| Arquivo | Seção | Digite |
|---|---|---|
| [`area.c`](capitulo-04/area.c) | 4.1 Dividir para entender |  |
| [`valor.c`](capitulo-04/valor.c) | 4.2 Protótipo e passagem por valor |  |
| [`estatica.c`](capitulo-04/estatica.c) | 4.3 Escopo e tempo de vida |  |
| [`maior.c`](capitulo-04/maior.c) | 4.5 Testar funções |  |
| [`macro.c`](capitulo-04/macro.c) | 4.6 O pré-processador |  |

### Capítulo 5. Vetores, matrizes e strings

| Arquivo | Seção | Digite |
|---|---|---|
| [`notas.c`](capitulo-05/notas.c) | 5.1 Vetores e índices |  |
| [`matriz.c`](capitulo-05/matriz.c) | 5.3 Matrizes |  |
| [`totais.c`](capitulo-05/totais.c) | 5.3 Matrizes |  |
| [`texto.c`](capitulo-05/texto.c) | 5.4 Strings |  |
| [`linha.c`](capitulo-05/linha.c) | 5.5 Ler uma linha | `Maria da Silva` |
| [`partes.c`](capitulo-05/partes.c) | 5.6 Funções de string |  |
| [`vazio.c`](capitulo-05/vazio.c) | 5.6 Funções de string |  |
| [`limpar.c`](capitulo-05/limpar.c) | 5.6 Funções de string |  |
| [`juntar.c`](capitulo-05/juntar.c) | 5.6 Funções de string |  |
| [`converter.c`](capitulo-05/converter.c) | 5.7 De texto para número |  |
| [`ler_int.c`](capitulo-05/ler_int.c) | 5.7 De texto para número | `5abc`, `3000000000`, `42` |

### Capítulo 6. Tipos compostos, arquivos e vários arquivos-fonte

| Arquivo | Seção | Digite |
|---|---|---|
| [`chamado.c`](capitulo-06/chamado.c) | 6.1 struct |  |
| [`abertura.c`](capitulo-06/abertura.c) | 6.1 struct |  |
| [`prioridade.c`](capitulo-06/prioridade.c) | 6.2 enum e typedef |  |
| [`arquivo.c`](capitulo-06/arquivo.c) | 6.3 Arquivos de texto |  |
| [`binario.c`](capitulo-06/binario.c) | 6.5 Arquivos binários |  |
| [`contador/contador.h`](capitulo-06/contador/contador.h) | 6.6 Separar em .h e .c |  |
| [`contador/contador.c`](capitulo-06/contador/contador.c) | 6.6 Separar em .h e .c |  |
| [`contador/main.c`](capitulo-06/contador/main.c) | 6.6 Separar em .h e .c |  |
| [`contador/Makefile`](capitulo-06/contador/Makefile) | 6.7 Makefile |  |
| [`contador/teste_contador.c`](capitulo-06/contador/teste_contador.c) | 6.8 Testar com make test |  |

### Capítulo 7. Ponteiros e memória dinâmica

| Arquivo | Seção | Digite |
|---|---|---|
| [`ponteiro.c`](capitulo-07/ponteiro.c) | 7.1 Endereços |  |
| [`trocar.c`](capitulo-07/trocar.c) | 7.2 Ponteiros como parâmetros |  |
| [`dividir.c`](capitulo-07/dividir.c) | 7.2 Ponteiros como parâmetros |  |
| [`vetor.c`](capitulo-07/vetor.c) | 7.3 Vetores e ponteiros |  |
| [`malloc.c`](capitulo-07/malloc.c) | 7.6 malloc, calloc e free | `5` |
| [`realloc.c`](capitulo-07/realloc.c) | 7.7 realloc e o vetor dinâmico |  |
| [`dono.c`](capitulo-07/dono.c) | 7.10 Quem libera |  |

### Capítulo 8. Recursão, busca, ordenação e complexidade

| Arquivo | Seção | Digite |
|---|---|---|
| [`fatorial.c`](capitulo-08/fatorial.c) | 8.1 Recursão |  |
| [`busca.c`](capitulo-08/busca.c) | 8.2 Busca linear e binária |  |
| [`selecao.c`](capitulo-08/selecao.c) | 8.4 Seleção e inserção |  |
| [`insercao.c`](capitulo-08/insercao.c) | 8.4 Seleção e inserção |  |
| [`merge.c`](capitulo-08/merge.c) | 8.5 Merge sort |  |
| [`quick.c`](capitulo-08/quick.c) | 8.6 Quick sort |  |
| [`ordem.c`](capitulo-08/ordem.c) | 8.7 Ponteiro para função, qsort e bsearch |  |
| [`ramais.c`](capitulo-08/ramais.c) | 8.7 Ponteiro para função, qsort e bsearch |  |

### Capítulo 9. Tipos abstratos e estruturas lineares

| Arquivo | Seção | Digite |
|---|---|---|
| [`pilha/pilha.h`](capitulo-09/pilha/pilha.h) | 9.1 Interface e implementação |  |
| [`pilha/pilha.c`](capitulo-09/pilha/pilha.c) | 9.1 Interface e implementação |  |
| [`pilha/main.c`](capitulo-09/pilha/main.c) | 9.1 Interface e implementação |  |
| [`lista.c`](capitulo-09/lista.c) | 9.2 Lista encadeada |  |
| [`ordenada.c`](capitulo-09/ordenada.c) | 9.2 Lista encadeada |  |
| [`sinais.c`](capitulo-09/sinais.c) | 9.3 Pilha |  |
| [`fila.c`](capitulo-09/fila.c) | 9.4 Fila circular |  |

### Capítulo 10. Árvores, filas de prioridade e tabela hash

| Arquivo | Seção | Digite |
|---|---|---|
| [`percursos.c`](capitulo-10/percursos.c) | 10.1 Árvores |  |
| [`arvore.c`](capitulo-10/arvore.c) | 10.2 Árvore binária de busca |  |
| [`remover.c`](capitulo-10/remover.c) | 10.2 Árvore binária de busca |  |
| [`pasta.c`](capitulo-10/pasta.c) | 10.3 Árvores com vários filhos |  |
| [`heap.c`](capitulo-10/heap.c) | 10.4 Heap e fila de prioridade |  |
| [`urgencia.c`](capitulo-10/urgencia.c) | 10.4 Heap e fila de prioridade |  |
| [`hash.c`](capitulo-10/hash.c) | 10.5 Tabela hash |  |

### Capítulo 11. Projeto final: sistema de chamados de suporte

| Arquivo | Seção | Digite |
|---|---|---|
| [`modelo.c`](capitulo-11/modelo.c) | 11.3 O tipo central |  |

### Apêndice. Outros recursos e tabelas de consulta

| Arquivo | Seção | Digite |
|---|---|---|
| [`eco.c`](apendice/eco.c) | Argumentos da linha de comando |  |
| [`bits.c`](apendice/bits.c) | Operadores bit a bit |  |
| [`uniao.c`](apendice/uniao.c) | union |  |
| [`formatos.c`](apendice/formatos.c) | Formatos de printf e scanf |  |

### Respostas dos desafios rápidos

| Arquivo | Seção | Digite |
|---|---|---|
| [`tres_linhas.c`](desafios/tres_linhas.c) | Desafios do capítulo 1 |  |
| [`previsao.c`](desafios/previsao.c) | Desafios do capítulo 2 |  |
| [`notas.c`](desafios/notas.c) | Desafios do capítulo 2 | `187` |
| [`tabuada.c`](desafios/tabuada.c) | Desafios do capítulo 3 | `7` |
| [`pares.c`](desafios/pares.c) | Desafios do capítulo 3 |  |
| [`maior_digitos.c`](desafios/maior_digitos.c) | Desafios do capítulo 4 |  |
| [`inverter.c`](desafios/inverter.c) | Desafios do capítulo 5 |  |
| [`produto_linhas.c`](desafios/produto_linhas.c) | Desafios do capítulo 6 |  |
| [`unir.c`](desafios/unir.c) | Desafios do capítulo 7 |  |
| [`algarismos.c`](desafios/algarismos.c) | Desafios do capítulo 8 |  |
| [`inverter_lista.c`](desafios/inverter_lista.c) | Desafios do capítulo 9 |  |

## Licença

O código desta pasta usa a [licença MIT](LICENSE): você pode usar, modificar e distribuir, mantendo o aviso de autoria e o texto da licença. A licença não vale para o texto do livro.
