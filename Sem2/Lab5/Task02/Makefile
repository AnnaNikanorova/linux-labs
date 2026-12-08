CC=gcc
CFLAGS=-Wall -Wextra -std=gnu11
# добавлен -rpath для поиска библиотеки в ./model
LDFLAGS=-L./model -lmodel -Wl,-rpath,./model
PROGRAM=task02

all: $(PROGRAM)

# зависимость от libmodel.so, а не libmodel.a
$(PROGRAM): main.o controller.o view.o model/libmodel.so
	$(CC) $(CFLAGS) -o $(PROGRAM) main.o controller.o view.o $(LDFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c main.c

controller.o: controller/controller.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c controller/controller.c -o controller.o

view.o: view/view.c
	$(CC) $(CFLAGS) -I./model -I./controller -I./view -c view/view.c -o view.o

# собираем libmodel.so
model/libmodel.so:
	make -C model

clean:
	rm -f *.o $(PROGRAM)
	make -C model clean

sizes:
	@echo "--- Размеры объектных файлов и библиотеки ---"
	@ls -l main.o controller.o view.o model/model.o model/libmodel.so
	@echo "--- Размер исполняемого файла ---"
	@ls -l $(PROGRAM)
	@echo "--- Сумма размеров .o файлов ---"
	@stat -c "%s" main.o controller.o view.o model/model.o | awk '{s+=$$1} END {print s " байт"}'

.PHONY: all clean sizes
