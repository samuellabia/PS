#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/*Écrivez le programme `compteur.c` qui incrémente et affiche un compteur à chaque fois qu’il reçoit le signal `SIGINT`. Au bout de 5 fois, il doit s’arrêter. L’incrémentation et l’affichage du compteur ne doivent pas être réalisés dans la fonction traitante (handler) (vous utiliserez une variable globale de type `volatile sigatomic_t`, comme vu en cours, et vous mettrez en place une section critique).
Vous prendrez garde de masquer le signal `SIGINT` dans le `main` pendant la section critique.*/


volatile sig_atomic_t signal_SIGINT=0;
int compteur=0;


void f(int sig){
    if (sig==SIGINT){
        signal_SIGINT=1;

    }
} 

int main(){
    

    sigset_t masque,tous, ancien;
    struct sigaction s;
    s.sa_handler=f;
    sigemptyset(&s.sa_mask);
    s.sa_flags=0;

    sigaction(SIGINT,&s,NULL);  //le handler réagit à SIGINT uniquement



    sigfillset(&masque);
    sigdelset(&masque, SIGINT); //on ne masque pas le sigint,c'est celui qu el'on veut écouter

    sigemptyset(&tous); //on garde tous les masques pour sigprocmask


//on bloque tous les signaux avant sigsuspend
    sigprocmask(SIG_BLOCK,&tous,&ancien);


    while(compteur<5){
        sigsuspend(&masque);
        if (signal_SIGINT==1){
            compteur++;
            printf("Le compteur vaut %d\n",compteur);
        }

    }


    //on restaure l'ancien masque
    sigprocmask(SIG_SETMASK,&ancien, NULL);
}