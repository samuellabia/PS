#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

/*## Exercice 1 
Écrivez un programme `proc_alarm.c` composé de deux processus. Le processus père génère un processus fils qui doit exécuter une fonction `traite` toutes les secondes, qui ne fait qu’afficher un message avec la primitive `write(STDOUT_FILENO,...)` (la fonction `printf` **ne doit pas** être utilisée dans une fonction traitante associée à un signal, la fonction n'étant pas *réentrante*).

Le processus père s'endort pendant 10 secondes puis prévient le fils qu’il doit s’arrêter en lui envoyant le signal `SIGUSR1`. Lorsque le processus fils reçoit l’ordre du père, il affiche un message et s’arrête effectivement, provoquant alors la terminaison du père. 

Vous utiliserez la primitive `alarm` pour la temporisation.

**Questions:**
- pourquoi faut-il faire appel à `sigaction` avant l'appel à `fork`?
- si on fait l'appel à `sigaction` dans le fils, que pourrait-il arriver ?s*/

int signal_recu=0;
char* fin="Je suis arreté";
char* message="J'éxécute la fonction traite\n";


void traite(){
    write(STDOUT_FILENO,message,strlen(message));
}


void f(int sig){
    (void)sig;
    switch (sig){
        case SIGALRM:
        traite();
        break;
        case SIGUSR1:
        signal_recu=1;
        write(STDOUT_FILENO,fin,strlen(fin));
        break;

    }
   
    
}

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}

int main(){
    sigset_t masque;
    sigfillset(&masque);
    sigdelset(&masque,SIGUSR1);

    struct sigaction s;
    s.sa_handler=f;
    sigemptyset(&s.sa_mask);
    s.sa_flags=0;
    if(sigaction(SIGUSR1, &s, NULL) == -1) raler("sigaction");
    if(sigaction(SIGALRM, &s, NULL) == -1) raler("sigaction");

    pid_t pid;
    pid=fork();
    switch (pid){
        case 0:
        alarm(1);
            if(!signal_recu){
                sigsuspend(&masque); //le processus attend le signal sigur1
            }

            break;

        case -1:
        raler("fork");
        break;

        default:
            sleep(10);
            kill(pid,SIGUSR1);
            wait(NULL);
           
    }
    exit(0);
    
}