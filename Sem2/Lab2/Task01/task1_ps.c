#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    int i;
    // Ограниченный цикл создания процессов (2 итерации)
    for (i = 0; i < 2; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            break; 
        }
    }

    if (i == 2) {
        printf("Родитель (PID: %d) работает. Жду 5 секунд...\n", getpid());
        sleep(5);
        printf("Родитель завершает работу.\n");
        exit(0);
    } else {
        printf("Дочерний процесс (PID: %d) создан. Жду завершения родителя...\n", getpid());
        sleep(6); 
        printf("Родитель умер. Дочерний процесс выполняет команду 'ps':\n");
        execlp("ps", "ps", "-f", NULL);
        perror("Ошибка exec");
        exit(1);
    }
    return 0;
}
