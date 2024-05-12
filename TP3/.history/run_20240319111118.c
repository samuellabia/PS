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


int main(int arg,char* argv[]){
    /*if (arg!=3){ 
        //on a ./run wc -l run.C
        print("Nombre d'arguments incorrect, il en faut 3")
    }*/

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
        case 0:
            int retExec;
            retExec=execvp(argv[1],argv+1);
        if (retExec==-1){
            exit(2); //le processus fils retourne 
            //raler("excvp");
         }

            //éxécuter la commande en utilisant execvp

        default:
        //le père attend le fils et exécute son code de retour
            if ((p=(wait(&raison)))==-1){
                raler("Wait");//gérer les errreurs de wait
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



    return 0;
}

}