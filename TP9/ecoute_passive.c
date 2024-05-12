#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>



char message[256]="J'ai reçu le signal sigusr1";
volatile sig_atomic_t signal_recu=0 ;

void f (int sig){
    switch(sig){
        case SIGUSR1:
            signal_recu=1;
            write(1,message,sizeof(message));
            break;

    } 
}

int main(){

    sigset_t masque;
    sigemptyset(&masque);  
    
    struct sigaction s;
    s.sa_handler=f;
    s.sa_flags=0;
    sigemptyset(&s.sa_mask); //on met le masque à 0 
    sigaction(SIGUSR1,&s,NULL); //le handler réagit à SIGUSR1

    //usage de sigsuspend
    if (!signal_recu){
        sigsuspend(&masque); //le programme attend les signaux non masqués, ici aucun signal n'est masqué 
    }
    



}