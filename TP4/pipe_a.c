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
    int raison; //variable utilisée par wait

    //message à transmettre
    char msg[]="Je suis le père et je transmets ce message à mon fils"; //attention à ne pas écrire char* message=""
    char recu[59];
    int pid;
    
    int tube[2]; //tube avant le fork
    if((pipe(tube))==-1){
        raler("pipe");
    }

    pid=fork(); //on crée le processus fils
    switch (pid){
        case -1:
            raler("fork");
            break;
        
        case 0:
            close(tube[1]); //le fils va lire donc on ferme l'extremité en écriture d'abord
            read(tube[0],recu,sizeof(recu)); //il lit l'entree en lecture et stocke son contenu dans recu
             //une fois le traitement fini on ferme l'extremite en écriture du tube
            
            
            printf("%s\n",recu); //on affiche le message 
            if (close(tube[0])==-1){
                raler("close fils");
            }
            exit(0); //toujours faire un exit pour les processus 
            break;
        



        default: //père  qui écrit dans tube[1]
            
            if (close(tube[0])==-1){
                raler("close tube[0]");
            } //donc on ferme tube[0]: extremité en lecture

            if(write(tube[1],msg,sizeof(msg))==-1){
                raler("write");
            } //il écrit dans tube[1] le message 
            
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