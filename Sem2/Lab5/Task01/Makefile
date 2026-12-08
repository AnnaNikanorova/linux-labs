CC=gcc
CFLAGS=-Wall -Wextra -std=gnu11
LDFLAGS=-L./model -lmodel
PROGRAM=task01

all: $(PROGRAM)

$(PROGRAM): main.o controller.o view.o model/libmodel.a
	$(CC) $(CFLAGS) -o $(PROGRAM) main.o controller.o view.o $(LDFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c main.c

controller.o: controller/controller.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c controller/controller.c -o controller.o

view.o: view/view.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c view/view.c -o view.o

model/libmodel.a:
	make -C model

clean:
	rm -f *.o $(PROGRAM)
	make -C model clean

# ДОБАВЛЕНО: цель для сравнения размеров (Требование методички)
sizes:
	@echo "--- Размеры объектных файлов и библиотеки ---"
	@ls -l main.o controller.o view.o model/model.o model/libmodel.a
	@echo "--- Размер исполняемого файла ---"
	@ls -l $(PROGRAM)
	@echo "--- Сумма размеров .o файлов ---"
	@stat -c "%s" main.o controller.o view.o model/model.o | awk '{s+=$$1} END {print s " байт"}'

.PHONY: all clean sizes
