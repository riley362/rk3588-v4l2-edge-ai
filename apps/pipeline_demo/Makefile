CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -pthread

all: pipeline_demo

pipeline_demo: pipeline_demo.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f pipeline_demo
