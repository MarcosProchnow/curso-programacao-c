CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

jogo: main.c velha.c velha.h
	clang $(CFLAGS) main.c velha.c -o jogo

test: velha.c testes.c velha.h
	clang $(CFLAGS) velha.c testes.c -o testes
	./testes
