# Exercício 07: Validador de datas

Implemente em `datas.c` três funções declaradas em `datas.h`. O cabeçalho e os testes `testes.c` já estão prontos e não devem mudar.

## Contrato

- `ano_bissexto(ano)`: devolve 1 se o ano for bissexto e 0 caso contrário. Um ano é bissexto quando é divisível por 4, exceto os divisíveis por 100, que só são bissextos se também forem divisíveis por 400.
- `dias_no_mes(mes, ano)`: devolve quantos dias o mês tem naquele ano. Fevereiro tem 29 dias em ano bissexto. Se o mês não estiver entre 1 e 12, devolve 0.
- `data_valida(dia, mes, ano)`: devolve 1 se os três valores formam uma data real e 0 caso contrário. O ano precisa ser maior ou igual a 1.

## Requisitos

- Cada função é uma função separada, sem `printf` e sem `scanf`.
- Use `ano_bissexto` dentro de `dias_no_mes`, e `dias_no_mes` dentro de `data_valida`.
- Compile sem nenhum aviso.

## Compilar e testar

```bash
make test
```

Se aparecer `ok` no final, a entrega está correta. Se um `assert` falhar, a mensagem mostra a linha do teste que não passou.
