#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}

/*le programme crée deux processus fils, le premier fils est l'écrivain, le second fils est le lecteur, le père attend la terminaison de ses deux fils.*/
int main(){
    int pid1,pid2;
    int tube[2];

    pipe(tube); //on crée le tube


    pid1=fork();
    //je ne peux pas de fork supplémentaire ici , car j'aurai déja deux pocessus et chacun en créerait encore un donc 4 au total au lieu de 3
    
    switch(pid1){
        case -1:
            raler("fork1");
            break;
        case 0:
             //premier processus écrivain  donc ls
            close(tube[0]);

            //  execlp("ls","ls","-l",NULL);  commande écrit par défaut sur la sortie stantard 
            //alors redirection d'abord

            dup2(tube[1],STDOUT_FILENO); //on écrira alors sur l'extremité ecriture

            execlp("ls","ls","-l",NULL);
            close(tube[1]);
            exit(0);
            break;
    }


    pid2=fork(); //on crée le second processus fils.

    switch (pid2)
    {
        case -1:
            raler("fork2");
            break;
        case 0:
        //deuxième processus lecteur donc wc

                close(tube[1]);
                //execlp("wc","wc","-l",NULL); prend l'entrée standard par défaut 

                //alors redirection vers la partie écriture du tube 

                dup2(tube[0],STDIN_FILENO);

                //on exécute ainsi la commande 
                execlp("wc","wc","-l",NULL);

                close(tube[0]); //on ferme l'extrémité utilisée
                exit(0);
                break;
    }

    
    
        
        //père 

        close(tube[0]);
        close(tube[1]);

        wait(NULL);
        wait(NULL);
        
        return 0;
 }