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
    char msg1[]="Je suis le fils 1 et je transmets ce message à mon frère";
    char recu[4096];
    int pid1;
    int pid2;

    int statut1;
    int statut2;
    
    int tube[2];
    if (pipe(tube)==-1){
        raler("pipe");
    }

    pid1=fork();  //2 forks on crée deux processus fils

    switch (pid1){
        case -1:
            raler("fork");
        case 0:
       
        close(tube[0]); //ferme l'extrémité en lecture puisque ce processus va  écrire 
        write(tube[1],msg1,sizeof(msg1)); 
        close(tube[1]); //on ferme le descripteur qu'on vient d'utiliser

        exit(0);

        default:
        close(tube[0]);
        close(tube[1]);
    

    }

     pid2=fork();
    
    switch (pid2){
    case -1:
        raler("fork");

    case 0:
        close(tube[1]);
        read(tube[0],recu, sizeof(recu)); //revoir fonctions read et writes
        printf("%s\n",recu); // il affiche le message
        close(tube[0]);
        exit(216);

    
    default:
        //close(tube[0]);
        //close(tube[1]);
        if(waitpid(pid1,&statut1,0)==-1 ){
            raler("wait fils 1");
        }

        if (waitpid(pid1,&statut2,0)==-1){
            raler("wait fils2");

        }

        else{
            if ( WIFEXITED ( statut1 )){
                printf ( "exit(%d)\n " , WEXITSTATUS ( statut2 )) ;

            }
            if ( WIFEXITED ( statut2 )){
                printf ( "exit(%d)\n " , WEXITSTATUS (statut2)) ;
            }

            else if ( WIFSIGNALED ( statut2 ))
                printf ( "signal % d\n " , WTERMSIG ( statut2 ));
            
             else if ( WIFSIGNALED ( statut1 ))
                printf ( "signal % d\n " , WTERMSIG ( statut1 )); 
            
            else
                printf ( "autre raison\n" ) ;

            


        }
        printf("Le code de retour de mes fils sont:%d  %d\n",statut1,statut2);
        

    }
    return 0;

}