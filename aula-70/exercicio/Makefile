CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: vetor.c testes.c vetor.h
	clang $(CFLAGS) -fsanitize=address,undefined vetor.c testes.c -o testes
	./testes

vazamentos: vetor.c testes.c vetor.h
	clang $(CFLAGS) vetor.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
