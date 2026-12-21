# Exercício 21: Frequência de palavras

Implemente em `palavras.c` um contador de frequência de palavras. O cabeçalho `palavras.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- Uma **palavra** é uma sequência de letras: `A` a `Z`, `a` a `z` e qualquer byte acima de 127 (as letras acentuadas do UTF-8 contam como letras). Espaços, pontuação, **dígitos** e quebras de linha separam as palavras: `gato2` é a palavra `gato`.
- **Só `A` a `Z` viram minúsculas**: `Casa` e `CASA` são a mesma palavra, mas `Água` e `água` são palavras diferentes.
- Palavras com 32 bytes ou mais são ignoradas.
- `contador_adicionar_texto` soma ao que já foi contado, em quantas chamadas for preciso.
- O relatório mostra as `n` palavras mais frequentes, da mais para a menos frequente; **com a mesma contagem, em ordem alfabética**.
- O contador precisa continuar rápido com milhares de palavras diferentes (palavras que caem no mesmo lugar da estrutura são tratadas: as **colisões**).
- Se o relatório não couber no buffer, devolve `false` e não escreve além do limite.
- **Sem vazamentos**: `make vazamentos` deve mostrar zero leaks.
- **Justifique** a estrutura escolhida no comentário do topo de `palavras.c`.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
