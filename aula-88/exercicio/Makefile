CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

test: editor.c testes.c editor.h
	clang $(CFLAGS) -fsanitize=address,undefined editor.c testes.c -o testes
	./testes

vazamentos: editor.c testes.c editor.h
	clang $(CFLAGS) editor.c testes.c -o testes_leaks
	leaks --atExit -- ./testes_leaks
