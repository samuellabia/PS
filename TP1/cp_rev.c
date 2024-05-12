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

    fd2=open(argv[2],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture avec création
    if (fd2==-1){
            raler("erreur ouvertur de du fichier 2");

    }
    taille = lseek(fd1, 0, SEEK_END); //AVEC SEEK_END ON RETOURNE LA TAILLE DU FICHIER si on a 0 
    if (taille == -1){
        raler("Erreur lors de la recherche de la taille du fichier");
    }

    printf("La taille du fichier est: %ld\n",taille); //la taille est de type off_t donc ld
    while (taille > 0){
        taille--; /*on diminue la taille de 1 au début car si on a un fichier 
        de 1000 octets par exemple, on aura des caractères sur 0 à 999
        comme plage comme dans un tableau*/

        if(lseek(fd1,taille,SEEK_SET)==-1) //on   deplace manuellement le curseur dans le fichier la poition absolue, on commence d'abord à la fin du fichier
        {
            raler("lseek:dans le while");

        }
        if (read(fd1, &c, 1) != 1){ //on lit un caracctère
            raler("read dans le while");
        }

        //on récupère un caractère
        if (write(fd2, &c, 1) != 1){ //pas de soucis ici car renvoie ce qu'il y a dé'écrit dans un seul caractère
            raler("write dans le while");
        }
    }

    if (close(fd1) == -1)
    {
       raler("close fd1");
    }
    if (close(fd2) == -1){
        raler("close fd2");
    }
    return EXIT_SUCCESS; 
}