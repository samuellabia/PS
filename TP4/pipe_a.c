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
    //int raison;
    int pid;
    char* msg="Je suis le père et je transmets ce message à mon fils";
    int tube[2];
    if((pipe(tube))==-1){
        raler("pipe");
    }; 
    pid=fork();
    switch (pid){
        case -1:{
            raler("fork");
        }
        case 0:{
            dup2(tube[0],0);

            close(tube[1]);
            read(tube[0],msg,sizeof(msg)); //le fils lit le message
            close(tube[0]);

        }

        default:{
           
            //processus lecteur
            dup2(tube[1],1);
            close(tube[0]); //on ferme l'ouverture en écriture"
             //va écrirre dans l'entrée standard
            if ((write(tube[1],msg,sizeof(msg)))==-1){
                raler("write");

            }

            if ((close(tube[1]))==-1){
                raler("close");
            };
    






        }
    }

}