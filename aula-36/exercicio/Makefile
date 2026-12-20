CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: numeros.c testes.c numeros.h
	clang $(CFLAGS) numeros.c testes.c -o testes
	./testes
