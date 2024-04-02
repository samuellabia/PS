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
    int tube1[2],tube2[2];
    int pid1,pid2,pid3;


    //on doit avoir au total 2 tubes

    /*TUBE 1 */
    if (pipe1(tub1)==-1){
        raler("pipe1");
    }

    pid1=fork();





    /*TUBE 2*/


    //on crée 3 processus fils 




    return 0;
}