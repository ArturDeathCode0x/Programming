CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -I. -Icores
SRC = main.c ascii/titulo.c cores/cores.c efeitos/efeitoescrita.c $(wildcard jogo/*.c)

cipher: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o cipher -lm

clean:
	rm -f cipher ranking.txt

.PHONY: clean
