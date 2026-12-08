CC=gcc
CFLAGS=-Wall -Wextra -std=gnu11
controller.o: controller.c controller.h
	$(CC) $(CFLAGS) -I../model -I../view -c controller.c -o controller.o
clean:
	rm -f *.o
.PHONY: clean
