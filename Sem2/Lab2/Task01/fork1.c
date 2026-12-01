#include <unistd.h>
#include <stdio.h>

int main(void) {
    fork();
    printf("I’m like Linux\n");
    sleep(15);
    return 0;
}
