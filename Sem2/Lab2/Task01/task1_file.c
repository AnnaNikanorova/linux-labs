#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Ошибка fork");
        return 1;
    } else if (pid == 0) {
        sleep(1); 
        FILE *file = fopen("data.txt", "r");
        if (file != NULL) {
            char buffer[256];
            if (fgets(buffer, sizeof(buffer), file) != NULL) {
                printf("[Дочерний процесс] Прочитано из файла: %s", buffer);
            }
            fclose(file);
        } else {
            printf("[Дочерний процесс] Не удалось открыть файл для чтения.\n");
        }
    } else {
        FILE *file = fopen("data.txt", "w");
        if (file != NULL) {
            fprintf(file, "Привет от родительского процесса! PID: %d\n", getpid());
            fclose(file);
            printf("[Родительский процесс] Данные записаны в файл.\n");
        }
        sleep(2);
    }
    return 0;
}
