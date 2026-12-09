CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

soma: soma.c
	@clang $(CFLAGS) soma.c -o soma

test: soma
	@./soma < entrada.txt | diff - esperado.txt && echo ok
