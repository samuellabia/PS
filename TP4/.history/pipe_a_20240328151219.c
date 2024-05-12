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
    int raison;
    char msg[]="Je suis le père et je transmets ce message à mon fils";
    char recu[4096];
    int pid;
    
    int tube[2];
    if((pipe(tube))==-1){
        raler("pipe");
    }

    pid=fork();
    switch (pid){
        case -1:{
            raler("fork");
        }
        case 0:{
            close(tube[1]);
            read(tube[0],recu,sizeof(recu));
            if (close(tube[0])==-1){
                raler("close fils");
            }
            printf("%s\n",recu);
            exit(0);
        

        }

        default:{
            
            close(tube[0]);
            write(tube[1],msg,sizeof(msg));
            
             //ferme l'extrémité en lecture
             //va écrirre dans l'entrée standard
            /*if ((write(tube[1],msg,sizeof(msg))){
                //raler("write");

            */
            if ((close(tube[1]))==-1){
                raler("close pere");
            }

            if(wait(&raison)==-1){
                raler("wait");
            }
            else{
            if ( WIFEXITED ( raison )){
                printf ( "exit(%d)\n " , WEXITSTATUS ( raison )) ;

            }
            else if ( WIFSIGNALED ( raison ))
                printf ( "signal % d\n " , WTERMSIG ( raison )) ;
            else
                printf ( "autre raison\n" ) ;

        }




        }
    }

}