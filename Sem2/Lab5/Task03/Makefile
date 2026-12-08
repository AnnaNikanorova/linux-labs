CC=gcc
CFLAGS=-Wall -Wextra -std=gnu11
# добавлен -ldl, убрана линковка с -lmodel
LDFLAGS=-ldl
PROGRAM=task03

all: $(PROGRAM)

$(PROGRAM): main.o controller.o view.o
	$(CC) $(CFLAGS) -o $(PROGRAM) main.o controller.o view.o $(LDFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c main.c

controller.o: controller/controller.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c controller/controller.c -o controller.o

view.o: view/view.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c view/view.c -o view.o

# Библиотека собирается отдельно, но НЕ передается линковщику
model/libmodel.so:
	make -C model

clean:
	rm -f *.o $(PROGRAM)
	make -C model clean

sizes:
	@echo "--- Размеры файлов ---"
	@ls -l main.o controller.o view.o model/model.o model/libmodel.so $(PROGRAM)
	@echo "--- Сумма размеров .o файлов ---"
	@stat -c "%s" main.o controller.o view.o model/model.o | awk '{s+=$$1} END {print s " байт"}'

.PHONY: all clean sizes
