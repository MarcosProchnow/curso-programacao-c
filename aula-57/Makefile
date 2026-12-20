CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

chamados: main.o chamados.o
	clang $(CFLAGS) main.o chamados.o -o chamados

main.o: main.c chamados.h
	clang $(CFLAGS) -c main.c

chamados.o: chamados.c chamados.h
	clang $(CFLAGS) -c chamados.c

test: chamados.c testes.c chamados.h
	clang $(CFLAGS) chamados.c testes.c -o testes
	./testes

clean:
	rm -f *.o chamados testes
