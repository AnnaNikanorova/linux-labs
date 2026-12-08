CC=gcc
CFLAGS=-Wall -Wextra -std=gnu11
AR=ar

libmodel.a: model.o
	$(AR) rcs libmodel.a model.o

model.o: model.c model.h
	$(CC) $(CFLAGS) -c model.c -o model.o

clean:
	rm -f *.o *.a

.PHONY: clean
