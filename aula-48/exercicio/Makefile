CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

analisador: main.c textos.c textos.h
	clang $(CFLAGS) main.c textos.c -o analisador

test: textos.c testes.c textos.h
	clang $(CFLAGS) textos.c testes.c -o testes
	./testes
