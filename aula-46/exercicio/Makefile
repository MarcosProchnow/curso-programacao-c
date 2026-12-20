CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

notas: main.c
	clang $(CFLAGS) main.c -o notas

test: notas
	@for e in testes/*.in; do \
		./notas < $$e | diff - $${e%.in}.out > /dev/null && echo "ok     $$e" || { echo "FALHOU $$e"; exit 1; }; \
	done
