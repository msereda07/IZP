CC=cc
CFLAGS=-std=c11 -Wall -Wextra -Werror -pedantic
LDFLAGS=-lm

all: flows

flows: flows.o
	$(CC) $(CFLAGS) flows.o -o flows $(LDFLAGS)

flows.o: flows.c
	$(CC) $(CFLAGS) -c flows.c -o flows.o

run: flows
	./flows

test: flows
	sh tests1.sh

stress: flows
	sh test_stress.sh

valgrind: flows
	valgrind --leak-check=full --show-leak-kinds=all ./flows data_100.txt 100 1 1 1 1

clean:
	rm -f flows flows.o