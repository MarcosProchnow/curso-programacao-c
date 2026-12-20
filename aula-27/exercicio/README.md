# Exercício 04: Calculadora com menu

Escreva em `main.c` uma calculadora que mostra um menu e repete até o usuário escolher sair.

O menu tem cinco opções: somar, subtrair, multiplicar, dividir e sair. Para as quatro operações, o programa pergunta dois números reais e mostra o resultado com duas casas decimais. Depois de cada operação, o menu aparece de novo. A opção 5 encerra o programa com a mensagem `Ate logo`.

## Exemplo

Entrada:

```
1
2
3
5
```

Saída:

```
1 - Somar
2 - Subtrair
3 - Multiplicar
4 - Dividir
5 - Sair
Escolha: Primeiro numero: Segundo numero: Resultado: 5.00
1 - Somar
2 - Subtrair
3 - Multiplicar
4 - Dividir
5 - Sair
Escolha: Ate logo
```

## Requisitos

- Use um laço que repete o menu até a opção 5.
- Use `switch` para escolher a operação.
- Leia os números com `scanf` em variáveis `double`.
- Divisão por zero mostra `Divisao por zero`, sem mostrar resultado.
- Opção fora de 1 a 5 mostra `Opcao invalida` e o menu volta.
- Compile sem nenhum aviso.

## Compilar e testar

```bash
make test
```

São quatro casos de teste, em `testes/`. Se aparecer `ok` no final, a entrega está correta.
