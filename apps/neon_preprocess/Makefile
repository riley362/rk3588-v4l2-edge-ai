CC ?= gcc
CFLAGS ?= -O3 -Wall -Wextra

all: neon_preprocess_bench

neon_preprocess_bench: neon_preprocess_bench.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f neon_preprocess_bench
