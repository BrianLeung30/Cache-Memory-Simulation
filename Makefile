CC = gcc
CFLAGS = -g -Wall -Werror -std=c99

all: csim

csim: cachesim.c functions.c
	$(CC) $(CFLAGS) -o cachesim cachesim.c functions.c -lm

#
# cleanup
#
clean:
	rm -rf *.o
	rm -rf *.tmp
	rm -f cachesim 
	rm -f trace.all trace.f*

