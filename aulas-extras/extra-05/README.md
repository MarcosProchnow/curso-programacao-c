# Aula extra 5: Falha de segmentação: como achar a linha

## Código da aula

[`quebrado.c`](quebrado.c), [`corrigido.c`](corrigido.c)

`quebrado.c` falha **de propósito**: é o programa investigado no vídeo. `corrigido.c` é a versão com a conferência.

Para achar a linha: compile com `-g -fsanitize=address,undefined` e rode, ou use `lldb ./quebrado` (no Linux, `gdb ./quebrado`) com os comandos `run` e `bt`.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`.
