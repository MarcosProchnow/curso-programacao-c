CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

estoque: main.o estoque.o
	clang $(CFLAGS) main.o estoque.o -o estoque

main.o: main.c estoque.h
	clang $(CFLAGS) -c main.c

estoque.o: estoque.c estoque.h
	clang $(CFLAGS) -c estoque.c

test: estoque.c testes.c estoque.h
	clang $(CFLAGS) estoque.c testes.c -o testes
	./testes

clean:
	rm -f *.o estoque testes
