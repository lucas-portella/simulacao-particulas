CC=gcc
FLAGS=-Wall -Wextra

all: main.c 
	$(CC) $(FLAGS) main.c -L./lib -lraylib -Wl,-rpath=./lib -o colisoes -lm

purge: 
	rm -f colisoes
