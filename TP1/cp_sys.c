#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}

int  main (int argc,char *argv[])
{
    int fd1 , fd2,taille; //éléments à récupérer
    ssize_t n ;

    if (argc!=4){
        printf("Nombre d'arguments incorrect");
        return 0;
    }
    fd1=open(argv[1],O_RDONLY); //ouverture dU premier  fichier en mode lecture
    if(fd1==-1)
    {
        raler("open fichier 1");
    }

    fd2=open(argv[2],O_WRONLY|O_CREAT,0666); //ouverture  deu second fichier en mode écriture avec création s'il n'exite pas encore
    if (fd2==-1){
            raler("open fichier 2");

    }
    taille=atoi(argv[3]);//je définis le troisème argument, la taill du buffer

    if (taille<1){
        printf("taille du buffer invalide");
        return 0;
        
    }
    char buffer[taille];


    while ((n=read(fd1,buffer,taille))>0){ //tant que l'on a pas encore lu tout le fichier, read >0
                //si l'écriture ne s'est pas bien passée,
                if (write(fd2,buffer,n)==-1){ //boucle imbriquée car à chaque read correspond un write
                    raler("write");
                }
    }
    if (n==-1){
        raler("read");
    }
    if  ((close(fd1))==-1){
        raler("close fichier1");
    }
    if ((close(fd2))==-1){
        raler("close fichier 2");
    }
}
