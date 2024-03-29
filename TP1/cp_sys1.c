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
    int fd1 , fd2; //éléments à récupérer
    char c;
    ssize_t n ;

    if (argc!=3){
        raler("Nombre d'arguments incorrect");
    }
    fd1=open(argv[1],O_RDONLY); //ouverture des fichiers en mode lecture
    if(fd1==-1)
    {
        raler("erreur lors de l'ouverture du fichier");
    }
    //else
    fd2=open(argv[2],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture avec création s'il n'exite pas encore
    if (fd2==-1){
            raler("erreur ouvertur de du fichier 2");

    }
   

    while ((n=read(fd1,&c,1))>0){ //tant que l'on a pas encore lu tout le fichier
                //si l'écriture ne s'est pas bien passée,
                if (write(fd2,&c,n)==-1){ //boucle imbriquée car à chaque read correspond un write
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