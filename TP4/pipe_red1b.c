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

int main(){
    int pid;
    int tube[2];

    //crée le pipe
    if (pipe(tube)==-1){
        raler("pipe");
    }

    //on crée un processus
    pid=fork();
    switch (pid){
        case -1:
            raler("fork");
            break;
        case 0:
            //écrivain ls -l utilise tube[1]
            if (close(tube[0])==-1){//ferme l'extrémité en lecture
                raler("close tube[0]");
            } 
            
            dup2(tube[1],STDOUT_FILENO);//une redirection , sortie stanrad vers l'ectremité en écriture
            execlp("ls","ls","-l",NULL); //exécute sa commande mais tube[1]

            if(close(tube[1])==-1){
                raler("close tube[1]");
            }
            break;

        default:
        //lecteur wc -l utilise tube[0]
           
            if (close(tube[1])==-1){
                raler("close tube[1]");

            } //ferme l'extrmité en écriture

            dup2(tube[0],STDIN_FILENO); //notre entrée standard est l'extremité en lecture tu tube
            execlp("wc", "wc","-l",NULL);
            if(close(tube[0])==-1){
                raler("close");
            }
            wait(NULL);
            





    }

}