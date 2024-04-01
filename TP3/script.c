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

int main(int argc,char* argv[]){
    if (argc!= 2) { //juste pour se servir de argc sinon le compilateur rale
        printf("Nombre d'arguments différents de 2\n");
        return 1;
    }
    int fd,pid; //descripteur du fichier toto à ouvrir et pid des processu sà créer.

    fd=open(argv[1],O_WRONLY|O_CREAT|O_TRUNC,0666);//ouverture du fichier toto en mode écriture
    if (fd==-1){
        raler("open");
    }

    pid=fork();
    switch(pid){
        case -1:
            raler("fork");
            break;
        case 0:
            //on effectue  la redirection
            dup2(fd,STDOUT_FILENO); //la sortie standard est maintenant un synonyme du descripteur du fichier ouvert
            execlp("ps","ps","eaux",NULL); //commande 1 à exécuter
            if(close(fd)==-1){
                raler("close");
            }

    }

    /*if (pid>0){
        fork();

    }*/







return 0;
}