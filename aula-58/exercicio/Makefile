CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

agenda: main.c agenda.c agenda.h
	clang $(CFLAGS) main.c agenda.c -o agenda

test: agenda.c testes.c agenda.h
	clang $(CFLAGS) agenda.c testes.c -o testes
	./testes
