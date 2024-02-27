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

int main(int argc,char* argv[])
{
    int fd1 , fd2; //int pour les primitives systèmes
    char c; //le caractère que l'on lira 
    //ssize_t n ;
    off_t taille; //valeur que renverra lseek
    if (argc!=3){
    return -1;
    
    }
    //on ouvre d'abord les fichiers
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
    taille = lseek(fd1, 0, SEEK_END); //AVEC SEEK_END ON RETOURNE LA TAILLE DU FICHIER
    if (taille == -1){
        raler("Erreur lors de la recherche de la taille du fichier");
    }
    while (taille > 0){
        taille--; //
        if(lseek(fd1,taille,SEEK_SET)==-1)
        {
            raler("erreur déplacement de la tete de lecture");

        }
        if (read(fd1, &c, 1) != 1){
            raler("Erreur lors de la lecture du fichier source");
        }
        if (write(fd2, &c, 1) != 1){
            raler("Erreur lors de l'écriture dans le fichier destination");
        }
    }

    if (close(fd1) == -1)
    {
       raler("Erreur lors de la fermeture du fichier source");
    }
    if (close(fd2) == -1){
        raler("Erreur lors de la fermeture du fichier destination");
    }
    return EXIT_SUCCESS; 
}
