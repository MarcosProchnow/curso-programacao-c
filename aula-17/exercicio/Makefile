CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

conta: main.c
	clang $(CFLAGS) main.c -o conta

test: conta
	@for n in 1 2 3; do echo "teste $$n"; ./conta < testes/$$n.in | diff - testes/$$n.out || exit 1; done; echo ok
