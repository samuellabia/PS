#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

volatile sig_atomic_t sigusr1_recu = 0;
volatile sig_atomic_t sigalrm_recu = 0;

char* fin = "Je suis arreté\n";
char* message = "J'exécute la fonction traite\n";

void handler(int sig) {
    if (sig==SIGUSR1){
        sigusr1_recu=1;
    }
    else if (sig==SIGALRM){
        sigalrm_recu=1;
        alarm(1); // Réinitialiser l'alarme pour déclencher à nouveau dans 1 seconde
    }
}

void raler(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    sigset_t masque,tous,ancien;
    sigfillset(&tous);
    sigfillset(&masque);
    sigdelset(&masque,SIGUSR1);
    sigdelset(&masque,SIGALRM);

    struct sigaction s;
    s.sa_handler = handler;
    sigemptyset(&s.sa_mask);
    s.sa_flags = 0;
    if (sigaction(SIGUSR1, &s, NULL) == -1 || sigaction(SIGALRM, &s, NULL) == -1) {
        raler("sigaction");
    }

    pid_t pid = fork();
    switch (pid) {
    case 0:
        alarm(1); // Déclenchement d'une alarme toutes les secondes
        sigprocmask(SIG_BLOCK,&tous,&ancien);
        while(!sigusr1_recu){
            sigsuspend(&masque);
            if (sigalrm_recu){
                write(STDOUT_FILENO,message,strlen(message));
                sigalrm_recu = 0;
            }
        }
        write(STDOUT_FILENO,fin,strlen(fin));
        sigprocmask(SIG_SETMASK,&ancien,NULL);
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
