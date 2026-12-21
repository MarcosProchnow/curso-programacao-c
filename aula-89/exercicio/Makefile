CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: atendimento.c testes.c atendimento.h
	clang $(CFLAGS) -fsanitize=address,undefined atendimento.c testes.c -o testes
	./testes

vazamentos: atendimento.c testes.c atendimento.h
	clang $(CFLAGS) atendimento.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
