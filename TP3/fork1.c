#include <sys/types.h>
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
    pid_t pid;
    pid_t fils;
    int raison;



    switch(pid=fork()){
        case -1:
            raler("fork");
            break;

        case 0: //cas du fils
    
            printf("Je suis le fils, mon pid est %d.\n.Celui de mon parent est %d\n" ,getpid(),getppid());
            exit(getpid()%10); //code de retour égal au dernier chiffre de son pid
        
        
            break;


        default:

        
            if ((fils=wait(&raison))==-1){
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
            
            printf("Je suis le père et mon pid est %d.\n Celui de mon fils est %d\n",getpid(),fils); //wait renvoie le pid du fils attendu
            printf("Le code de retour de mon fils est %d\n",WEXITSTATUS(raison));
            }


return 0;

}
    
