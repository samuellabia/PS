#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

volatile sig_atomic_t signal_SIGUSR1=0, signal_SIGINT=0;

void f(int sig){
    switch (sig)
    {
    case SIGINT:
        signal_SIGINT=1;
        
        break;
    case SIGUSR1:
        
        signal_SIGUSR1=1;
    } 
}


int main(){
   
    sigset_t masque,tous,ancien;
    
    //on met en place un masque pour bloquer les signaux autres que sigusr1 et sigint
    sigfillset(&masque);
    sigdelset(&masque,SIGUSR1);
    sigdelset(&masque,SIGINT);//on masque tout sauf sigusr1 et sigint

    // le masque tous, on met ses bits à 0
    sigemptyset(&tous);

    //on remplit la structure sigaction
    struct sigaction s; 
    s.sa_handler=f;
    s.sa_flags=0;
    sigemptyset(&s.sa_mask); //on met le masque à 0 
    sigaction(SIGUSR1, &s, NULL);
    sigaction(SIGINT, &s, NULL);

    char message_usr1[29]="j'ai reçu le signal sigusr1";
    char message_sigint[29]="J'ai reçu le signal sigint";

    //SECTION CRITIQUE

    //on fait appel à sigprocmask 
    sigprocmask(SIG_BLOCK,&tous,&ancien); //je bloque tous les signaux != SIGINT et SIGUSR1
    
    //tant que le signal n'est pas sigint
    while(signal_SIGINT!=1){
        sigsuspend(&masque);
        if (signal_SIGUSR1==1){
            printf("%s",message_usr1 );
        }
    }
    printf("%s",message_sigint);

    
    sigprocmask(SIG_SETMASK,&ancien,NULL); //on remet en place l'ancien masque

}