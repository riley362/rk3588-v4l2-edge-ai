CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra
LDLIBS ?=

all: v4l2_capture

v4l2_capture: v4l2_capture.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f v4l2_capture *.yuv
