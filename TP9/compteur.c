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
    sigset_t masque,masque_sigint, ancien;
    //initialisation de la structure sigaction
    struct sigaction s;
    s.sa_handler=f;
    s.sa_flags=0;
    sigemptyset(&s.sa_mask); //aucun autre signal n'est bloqué pendant l'exécution 
    sigaction(SIGINT,&s,NULL); //on réagit à SIGINT


//masque pour sigsuspend
    sigfillset(&masque); //on remplit le masque
    sigdelset(&masque, SIGINT); //on ne masque pas le sigint,c'est celui que l'on veut écouter
    
//pour sigprocmask
    sigemptyset(&masque_sigint); //on garde tous les masques pour sigprocmask
    sigaddset(&masque_sigint,SIGINT); //on ajoute le masque sigint pour
//on bloque tous les signaux avant sigsuspend

    sigprocmask(SIG_BLOCK,&masque_sigint,&ancien);
    while(compteur<5){
        sigsuspend(&masque); //le masque ne contient pas le signal que l'on veut attendre
        if (signal_SIGINT==1){
            compteur++;
            printf("Le compteur vaut %d\n",compteur);
        }

    }

    //on restaure l'ancien masque
    sigprocmask(SIG_SETMASK,&ancien, NULL);
}