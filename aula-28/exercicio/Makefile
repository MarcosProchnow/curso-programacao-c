CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

jogo: main.c
	clang $(CFLAGS) main.c -o jogo

test: jogo
	@for n in 1 2 3 4; do echo "teste $$n"; ./jogo < testes/$$n.in | diff - testes/$$n.out || exit 1; done; echo ok
