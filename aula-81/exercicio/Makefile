CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: ranking.c testes.c ranking.h
	clang $(CFLAGS) -fsanitize=address,undefined ranking.c testes.c -o testes
	./testes

vazamentos: ranking.c testes.c ranking.h
	clang $(CFLAGS) ranking.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
