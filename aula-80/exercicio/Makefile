CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: recursao.c testes_potencia.c recursao.h
	clang $(CFLAGS) -fsanitize=address,undefined recursao.c testes_potencia.c -o testes_potencia
	./testes_potencia

hanoi: recursao.c testes_hanoi.c recursao.h
	clang $(CFLAGS) -fsanitize=address,undefined recursao.c testes_hanoi.c -o testes_hanoi
	./testes_hanoi
