#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>



char message[256]="J'ai reçu le signal sigusr1";
volatile sig_atomic_t signal_recu=0 ;

void f (int sig){
    if(sig==SIGUSR1){
        write(1,message,sizeof(message));

    }
    
}


int main(){
    struct sigaction s;
    s.sa_handler=f;
    s.sa_flags=0;
    sigemptyset(&s.sa_mask);
    sigaction(SIGUSR1,&s,NULL);
    

    while(1){
        pause();

    }






}
