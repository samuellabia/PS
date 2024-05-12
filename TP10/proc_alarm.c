#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

volatile sig_atomic_t signal_recu = 0;
char* fin = "Je suis arreté\n";
char* message = "J'exécute la fonction traite\n";

void traite() {
    write(STDOUT_FILENO, message, strlen(message));
}

void handler_sigusr1(int sig) {
    (void)sig;
    signal_recu = 1;
    write(STDOUT_FILENO, fin, strlen(fin));
}

void handler_sigalrm(int sig) {
    (void)sig;
    traite();
    alarm(1); // Réinitialiser l'alarme pour déclencher à nouveau dans 1 seconde
}

void raler(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    struct sigaction s_usr1, s_alrm;
    s_usr1.sa_handler = handler_sigusr1;
    s_alrm.sa_handler = handler_sigalrm;
    sigemptyset(&s_usr1.sa_mask);
    sigemptyset(&s_alrm.sa_mask);
    s_usr1.sa_flags = 0;
    s_alrm.sa_flags = 0;
    if (sigaction(SIGUSR1, &s_usr1, NULL) == -1 || sigaction(SIGALRM, &s_alrm, NULL) == -1) {
        raler("sigaction");
    }

    pid_t pid = fork();
    switch (pid) {
    case 0:
        // Processus fils
        alarm(1); // Déclenchement d'une alarme toutes les secondes
        while (!signal_recu) {
            // En attente du signal SIGUSR1 du processus père
        }
        break;

    case -1:
        raler("fork");
        break;

    default:
        // Processus père
        sleep(10); // Endormissement pendant 10 secondes
        kill(pid, SIGUSR1); // Envoi du signal SIGUSR1 au fils
        wait(NULL); // Attendre la terminaison du fils
        break;
    }
    return 0;
}
