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
    int fd1 , fd2,taille; //int pour les primitives systèmes
    ssize_t n ;
    //on ouvre d'abord les fichiers

    if (argc!=4){
        raler("Nombre d'arguments incorrect");
    }
    fd1=open(argv[1],O_RDONLY); //ouverture des fichiers en mode lecture
    if(fd1==-1)
    {
        raler("erreur lors de l'ouverture du fichier");
    }
    //else
    fd2=open(argv[2],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture avec création
    if (fd2==-1){
            raler("erreur ouvertur de du fichier 2");

    }
    taille=atoi(argv[3]);//je définis le troisème argument, la taill du buffer

    if (taille<1){
        raler("taille du buffer invalide");
        
    }
    char buffer[taille];


    while ((n=read(fd1,buffer,taille))>0){ //tant que l'on a pas encore lu tout le fichier
                //si l'écriture ne s'est pas bien passée,
                if (write(fd2,buffer,n)==-1){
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