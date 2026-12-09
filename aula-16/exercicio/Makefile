CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

conversor: main.c
	clang $(CFLAGS) main.c -o conversor

test: conversor
	@for n in 1 2 3; do echo "teste $$n"; ./conversor < testes/$$n.in | diff - testes/$$n.out || exit 1; done; echo ok
