# Exercício 05: Jogo de adivinhação

Escreva em `main.c` um jogo em que o jogador tenta descobrir um número secreto.

Nesta primeira versão, o número secreto é fixo: **7**, guardado em uma constante. O jogador tem no máximo **5 tentativas**, também em uma constante. A cada tentativa, o programa mostra `Tentativa N: `, lê o palpite e responde `Muito baixo` ou `Muito alto`. Quando o jogador acerta, o jogo mostra `Acertou na tentativa N` e termina. Se as 5 tentativas acabam, mostra `Acabaram as tentativas. O numero era 7`.

## Exemplo

Entrada:

```
3
9
7
```

Saída:

```
Tentativa 1: Muito baixo
Tentativa 2: Muito alto
Tentativa 3: Acertou na tentativa 3
```

## Requisitos

- Guarde o número secreto e o limite de tentativas em constantes.
- Use um laço que para ao acertar ou quando as tentativas acabam.
- Compile sem nenhum aviso.
- Depois que os testes passarem, troque o número fixo por um sorteio com `rand` e `srand`, de 1 a 10, e confira a mudança jogando.

## Compilar e testar

```bash
make test
```

São quatro casos de teste, em `testes/`, todos com o número secreto 7. Se aparecer `ok` no final, a entrega está correta.
