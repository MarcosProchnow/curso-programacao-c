CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

cartao: main.c
	clang $(CFLAGS) main.c -o cartao

test: cartao
	@./cartao | diff - esperado.txt && echo ok
