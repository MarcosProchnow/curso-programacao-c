CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
FONTES = chamado.c cadastro.c atendimento.c testes.c

test: $(FONTES) chamado.h cadastro.h atendimento.h
	clang $(CFLAGS) -fsanitize=address,undefined $(FONTES) -o testes
	./testes

vazamentos: $(FONTES) chamado.h cadastro.h atendimento.h
	clang $(CFLAGS) $(FONTES) -o testes_leaks
	leaks --atExit -- ./testes_leaks
