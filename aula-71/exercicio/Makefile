CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: arquivo.c testes.c arquivo.h
	clang $(CFLAGS) -fsanitize=address,undefined arquivo.c testes.c -o testes
	./testes

vazamentos: arquivo.c testes.c arquivo.h
	clang $(CFLAGS) arquivo.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
