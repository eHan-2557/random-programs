.PHONY: run compile clean
.DELETE_ON_ERROR:

CC = gcc
CFLAGS = -Wall -Wextra -g -O3 -march=native

run: compile
	@./../bin/coin_flipper $(ARGS)
compile:
	@gcc $(CFLAGS) -o ../bin/coin_flipper coin_flip.c
clean:
	rm -r ../bin/coin_flipper 2> /dev/null
