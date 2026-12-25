.PHONY: run compile clean
.DELETE_ON_ERROR:

run: compile
	@./coin_flipper $(ARGS)
compile:
	@gcc -Wall -O3 -march=native -o coin_flipper coin_flip.c
clean:
	rm -r coin_flipper 2> /dev/null
