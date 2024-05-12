#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

volatile sig_atomic_t signal_recu=0;

void f(int sig){
    (void)sig;
    signal_recu=1;
}


int main(){
    struct sigaction s;
    s.sa_handler=f;
    sigemptyset(&s.sa_mask);
    sigaction(SIGINT,&s,NULL);
    s.sa_flags=0;

    
    sigset_t tous,ancien;
    sigfillset(&tous); //on remplit le masque 

    sleep(3); //attend 3 secondes

    sigprocmask(SIG_BLOCK,&tous,&ancien);
    sleep(3);
    sigdelset(&tous,SIGINT);
    if(signal_recu==0){
        sigsuspend(&tous);
    }
    printf("Je suis recu!\n");
    
    sigprocmask(SIG_SETMASK,&ancien,NULL);
    sleep(3);
    return 0;
}

/*## Exercice 5 : masquage de signaux
Écrivez un programme `masque.c` qui, à la réception du signal `SIGINT`, affiche un message.
 Après la mise en place de la fonction associée au signal, le programme :

- attend trois secondes (avec `sleep`)
- masque le signal `SIGINT` avec `sigprocmask` puis attend 3 secondes
- démasque le signal `SIGINT`
- attend 3 secondes
- se termine normalement
*/