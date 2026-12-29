.PHONY: all asm clean

CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDFLAGS = -lrt

all: sum_O0 sum_O2 asm

sum_O0: sum_bench.c
	$(CC) $(CFLAGS) -O0 sum_bench.c -o sum_O0 $(LDFLAGS)

sum_O2: sum_bench.c
	$(CC) $(CFLAGS) -O2 sum_bench.c -o sum_O2 $(LDFLAGS)

asm: sum_O0.s sum_O2.s

sum_O0.s: sum_bench.c
	$(CC) $(CFLAGS) -O0 -S sum_bench.c -o sum_O0.s

sum_O2.s: sum_bench.c
	$(CC) $(CFLAGS) -O2 -S sum_bench.c -o sum_O2.s

clean:
	rm -f sum_O0 sum_O2 sum_O0.s sum_O2.s
