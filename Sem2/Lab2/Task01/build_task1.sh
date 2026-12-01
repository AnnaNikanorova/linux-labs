#!/bin/sh
echo " Начало поэтапной компиляции task1_file.c "

echo "1. Препроцессинг..."
gcc -E task1_file.c -o task1_file.i

echo "2. Компиляция в ассемблерный код..."
gcc -S task1_file.i -o task1_file.s

echo "3. Ассемблирование в объектный файл..."
gcc -c task1_file.s -o task1_file.o

echo "4. Линковка (связывание) в исполняемый файл..."
gcc -o task1_file_program task1_file.o

echo "=== Сборка успешно завершена! ==="
