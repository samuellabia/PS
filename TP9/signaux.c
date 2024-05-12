#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// faire un sigaction pour chaque signal
// SIGSTOP ET SIGKILL

/*Écrivez un programme qui attend l’arrivée d’un signal (entre 1 et 31), affiche sa signification (par exemple : `illegal instruction` pour `SIGILL`)  puis se termine.
Vous pouvez utiliser la fonction de bibliothèque `psignal` pour afficher la signification d’un signal.
L'affichage ne se fera pas dans la fonction traitante.
Vous testerez votre programme avec la commande `kill`.*/

volatile sig_atomic_t signal_recu = 0;

void f(int sig)
{
    signal_recu = sig; // pas faire d'affichage mais un  //psignal(sig, NULL); //on affiche dans le traitant
}

int main()
{
    // initialise sigaction
    struct sigaction s;
    s.sa_handler = f;
    sigemptyset(&s.sa_mask);
    s.sa_flags = 0;

    // masque pour sigsuspend?
    sigset_t masque, ancien;
    sigfillset(&masque);
    
    for (int i = 1; i <= 31; i++)
    {
        if (i != SIGSTOP && i != SIGKILL)
        {
            sigaction(i, &s, NULL); // on définit l'action pour chasue signal
            sigdelset(&masque, i);
        }
    }
    
    //section critique
    sigprocmask(SIG_BLOCK, &masque, &ancien); //onlboque  temporaieme les signaux y compris celuoi que l'on veut écouter
    
    if (signal_recu ==0)
    {
        sigsuspend(&masque);
    }
    psignal(signal_recu,"Signal recu"); //une fois ici le processus est rétabli
    sigprocmask(SIG_SETMASK, &ancien, NULL);
    //fin section critique
}