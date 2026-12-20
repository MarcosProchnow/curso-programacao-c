CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

# Escreva aqui as regras do programa "estoque": main.o, estoque.o e a ligação dos dois.
# Cada .o depende do seu .c e do estoque.h.

test: estoque.c testes.c estoque.h
	clang $(CFLAGS) estoque.c testes.c -o testes
	./testes

clean:
	rm -f *.o estoque testes
