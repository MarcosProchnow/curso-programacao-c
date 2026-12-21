# Exercício 17: Desfazer e refazer

Implemente em `editor.c` o núcleo de um editor de texto com desfazer e refazer. O cabeçalho `editor.h` e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- `editor_escrever` acrescenta um trecho ao fim do documento. Trecho `NULL`, vazio ou com 64 caracteres ou mais é recusado, sem alterar nada.
- `editor_desfazer` retira o último trecho escrito que ainda vale. Sem nada para desfazer, devolve `false`.
- `editor_refazer` devolve o último trecho desfeito. Sem nada para refazer, devolve `false`.
- **Depois de uma escrita nova, não há mais nada para refazer.** Os trechos desfeitos antes dela são descartados e liberados.
- `editor_texto` nunca devolve `NULL`: documento vazio é `""`.
- Use pilhas para desfazer e refazer, e **justifique** a escolha no comentário do topo de `editor.c`.

## Compilar e testar

```bash
make test
```

```bash
make vazamentos
```

`make test` usa o AddressSanitizer e o UBSan. `make vazamentos` usa o `leaks` do macOS. No Linux, compile `testes_leaks` e rode `valgrind --leak-check=full ./testes_leaks`.
