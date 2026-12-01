#!/bin/sh
gcc -E test.c -o test.i
gcc -S test.i -o test.s
gcc -c test.s -o test.o
gcc -o testprogram test.o
echo "Сборка завершена!"
