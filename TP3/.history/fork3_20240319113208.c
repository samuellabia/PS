 #include <sys/types.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char* argv[]){
    if (argc!=2){
        print("Nombre d'arguments différents de 2");
    }

    int pid;
    char* NomFichier=argv[1];
    int fd;

    fd=open(NomFichier,O_RDONLY);

    //on crée les processus 

    switch(pid=fork()){
        case -1:
        raler("fork");
        case 0:

        default:


    }

}