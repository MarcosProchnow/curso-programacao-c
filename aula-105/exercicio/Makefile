CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
FONTES = chamado.c cadastro.c atendimento.c sistema.c
CABECALHOS = chamado.h cadastro.h atendimento.h sistema.h

test: $(FONTES) testes.c $(CABECALHOS)
	clang $(CFLAGS) -fsanitize=address,undefined $(FONTES) testes.c -o testes
	./testes

integracao: $(FONTES) testes_integracao.c $(CABECALHOS)
	clang $(CFLAGS) -fsanitize=address,undefined $(FONTES) testes_integracao.c -o testes_integracao
	./testes_integracao

vazamentos: $(FONTES) testes.c $(CABECALHOS)
	clang $(CFLAGS) $(FONTES) testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks

chamados: $(FONTES) main.c $(CABECALHOS)
	clang $(CFLAGS) $(FONTES) main.c -o chamados

limpar:
	rm -rf testes testes_leaks testes_integracao chamados *.dSYM sistema_teste.txt integracao_*.txt
