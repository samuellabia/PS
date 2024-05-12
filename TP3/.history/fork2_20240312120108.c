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

int fork2(int n){
    pid_t tabprocess[n];
    pid_t pid;
    int raison;
    //cr&er n processus de processu numérotés de i à n61;
    //int tabprocess[n];
    for (int i=0;i<n;i++){
        pid=fork();
        if (pid==-1){
            raler("fork");
        }
        else if (pid==0){
            //tabprocess[i]=getpid();
            //printf("Fils %d:,pid: %d\n",i,tabprocess[i]);
            exit(i);

        }
        else{
            //printf("Je suis le père\n");

        }
    }
    //print("i");
    for (int i=0;i<n;i++){
        if (wait(&raison)==-1){ //le code de retour dans  rauson chit'e retiurne une valeur
            raler("wait");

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
            printf("Le pid de mon fils est %d\n",wait(&raison));//chaque valeur du tableau correpond au pid
            printf("Le code de retour de mon fils est %d\n",WEXITSTATUS(raison));


        }
    }
    return 0;
}

int main(){
    int n=6;
    fork2(n);
    return 0;
}

    /*switch(pid){
            case -1:
            raler("fork");
            case 0:
            printf("Je suis le fils numéro %d:\n",i);
            exit(i); //code correspondant à l'ordre de lancement



    
        }

    }*/
