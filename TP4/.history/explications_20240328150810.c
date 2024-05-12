#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <aio.h>

int main() {
    printf("Avant fork\n");

    pid_t pid = fork();

    if (pid == 0) {
        // Nous sommes dans le processus enfant
        printf("Je suis le processus enfant\n");
    } else if (pid > 0) {
        // Nous sommes dans le processus parent
        printf("Je suis le processus parent\n");
    }

    printf("Après fork\n");

    return 0;
}
