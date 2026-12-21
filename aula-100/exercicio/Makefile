CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: palavras.c testes.c palavras.h
	clang $(CFLAGS) -fsanitize=address,undefined palavras.c testes.c -o testes
	./testes

vazamentos: palavras.c testes.c palavras.h
	clang $(CFLAGS) palavras.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
