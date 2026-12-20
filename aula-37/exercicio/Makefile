CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: datas.c testes.c datas.h
	clang $(CFLAGS) datas.c testes.c -o testes
	./testes
