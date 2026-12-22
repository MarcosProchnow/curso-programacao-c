CC = clang
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

programa: main.o contador.o
	$(CC) $^ -o $@

main.o contador.o: contador.h

clean:
	rm -rf programa teste *.o *.dSYM

SAN = -fsanitize=address,undefined

test: teste_contador.c contador.c contador.h
	$(CC) $(CFLAGS) $(SAN) \
	    teste_contador.c contador.c -o teste
	./teste

.PHONY: clean test
