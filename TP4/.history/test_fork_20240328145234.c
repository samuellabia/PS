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
    printf("je veux manger des sushis\n");
    //int pid=fork();
    /*if (pid==0 || pid>0){
         //ici vu que je donne une condition seul le fils  exécute le code en question.
    }*/
    return 0;
}