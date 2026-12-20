CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

calculadora: main.c
	clang $(CFLAGS) main.c -o calculadora

test: calculadora
	@for n in 1 2 3 4; do echo "teste $$n"; ./calculadora < testes/$$n.in | diff - testes/$$n.out || exit 1; done; echo ok
