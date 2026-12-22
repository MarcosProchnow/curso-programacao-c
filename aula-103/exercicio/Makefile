CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
FONTES = chamado.c cadastro.c testes.c

test: $(FONTES) chamado.h cadastro.h
	clang $(CFLAGS) -fsanitize=address,undefined $(FONTES) -o testes
	./testes

vazamentos: $(FONTES) chamado.h cadastro.h
	clang $(CFLAGS) $(FONTES) -o testes_leaks
	leaks --atExit -- ./testes_leaks
