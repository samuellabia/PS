#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

/*Écrivez le programme `ecoute_active.c` qui, à chaque réception du signal `SIGUSR1`, affiche un message sur la sortie standard avec `write`. L'attente du signal s'effectue de manière active à l'aide d'une boucle infinie.*/

char message[256]="J'ai reçu le signal sigusr1\n";
volatile sig_atomic_t signal_recu=0 ;


void f (int sig){
    if(sig==SIGUSR1){
        write(1,message,strlen(message));
    }
}


int main(){
    struct sigaction s;
    s.sa_handler=f;
    s.sa_flags=0;
    sigemptyset(&s.sa_mask);
    sigaction(SIGUSR1,&s,NULL);

    while(1){
    }
}
