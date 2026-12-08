CC=gcc
# добавлен -fPIC для позиционно-независимого кода
CFLAGS=-Wall -Wextra -std=gnu11 -fPIC

# первая цель — динамическая библиотека (по умолчанию собирается она)
libmodel.so: model.o
	$(CC) -shared -o libmodel.so model.o

model.o: model.c model.h
	$(CC) $(CFLAGS) -c model.c -o model.o

clean:
	rm -f *.o *.so

.PHONY: clean
