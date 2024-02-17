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
    int fd1 , fd2; //int pour les primitives systèmes
    char c ; ssize_t n ;
    //on ouvre d'abord les fichiers
    fd1=open(argv[1],O_RDONLY); //ouverture des fichiers en mode lecture
    if(fd1==-1)
    {
        raler("erreur lors de l'ouverture du fichier");
    }
    else
    {
        fd2=open(argv[2],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture avec création
        if (fd2==-1){
            raler("erreur ouverture du fichier 2");

        }

    
        else{
            //on doit lire 
            n=read(fd1,&c,1);
            while (n>0){ //tant que l'on a pas encore lu tout le fichier
                //si l'écriture ne s'est pas bien passée,
                if (write(fd2,&c,1)==-1){
                    raler("write");
                }
            }
            if  (close(fd1==-1)){
                raler("fermeture");
               }
            if (close(fd2==-1)){
                    raler("fermeture");
            }

               }
            }
            //onn doit fermr les fichiers
 }