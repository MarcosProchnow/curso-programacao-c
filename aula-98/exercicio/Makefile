CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: pastas.c testes.c pastas.h
	clang $(CFLAGS) -fsanitize=address,undefined pastas.c testes.c -o testes
	./testes

vazamentos: pastas.c testes.c pastas.h
	clang $(CFLAGS) pastas.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
