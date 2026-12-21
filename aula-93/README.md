# Aula 93: Árvore binária de busca: remover e liberar

## Nesta aula

- Remover um valor sem quebrar a regra da árvore
- Três casos: folha, um filho e dois filhos
- Dois filhos: trocar pelo sucessor
- Devolver cada nó removido com free

## Código da aula

Arquivos construídos no vídeo: [`busca.c`](busca.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Troque o sucessor pelo predecessor
2. Remova todos os valores, um a um, da raiz
3. Confira o em ordem após cada remoção
4. Rode o leaks: o resultado deve ser zero
