#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>


//faire un sigaction pour chaque signal




//SIGSTOP ET SIGKILL




void f(int sig){
    //pas faire d'affichage mais un 
    psignal(sig, NULL); //on affiche dans le traitant
}

//utiliser une variable globale pour chaque signal , ici un tableau par exemple.





int main(){
    
    int signaux[31];
    for ()
    struct sigaction s;
    sigetmptyset(&s.sa_mask);
    sigaction()
    //sigdelset(&s.sa_mask,SIGSTOP);
    //sigdelset(&s.sa_mask,SIGKILL);

    int i;

    for (i=0;i>31;i++){

    }





    while(){

    }

}