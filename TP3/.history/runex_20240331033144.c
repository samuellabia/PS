#include <sys/types.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>


void raler (const char * msg) 
{
    perror (msg);
    exit (EXIT_FAILURE);
}


int main(int argc,char* argv[]){
    /*if (arg!=3){ 
        //on a ./run wc -l run.C
        print("Nombre d'arguments incorrect, il en faut 3")
    }*/

    argc=strlen(*argv);
    printf("argc %d\n",argc);


    pid_t pid,p; //wait renvoie le pid de celui qui se termine
    int raison;
    //char* prog=argv[1]; //programme à exécuter     
    //char* commande="";
    /*int i=0;
    while(argv!=NULL){
        i++;
        commande[i]=argv[]

    }*/

    switch (pid= fork()){
        case -1:
            raler("fork");
            break;
        case 0:
            int retExec;
            retExec=execvp(argv[1],argv+1); //on exécute la commande argv+1 pour prendre l'argument numéro 2 qui est la commande à exécuter 
        if (retExec==-1){
            exit(2); //si commande non valide, on retourne 2
         }
         break;

        default:
            if ((p=(wait(&raison)))==-1){
                raler("Wait");
            }
            else{
                if ( WIFEXITED (raison )){
                    printf ( "exit(%d)\n " , WEXITSTATUS ( raison )) ;

            }
                else if ( WIFSIGNALED ( raison )){
                    printf ( "signal % d\n " , WTERMSIG ( raison ));
            }
                else{
                    printf ( "autre raison\n" ) ;
            }


    }

    
}
return 0;
}
 //la commande wc _l ne compte pas la dernière ligne si elle ne se termine pas par un saut de ligne
