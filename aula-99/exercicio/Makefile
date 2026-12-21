CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: triagem.c testes.c triagem.h
	clang $(CFLAGS) -fsanitize=address,undefined triagem.c testes.c -o testes
	./testes

vazamentos: triagem.c testes.c triagem.h
	clang $(CFLAGS) triagem.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
