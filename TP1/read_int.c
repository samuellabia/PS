#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>


void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}
int main(int argc,char* argv[]){
    
    int64_t chiffre; //chiffres de l'entier à lire dans le fichier
    off_t pos; //la position de l'entier à lire qui sera donnée en argument
    int fd; //le fichier à lire

    if (argc!=3){ //la commande se
        printf("Nombre d'arguments incorrect");
    }
    pos=atoll(argv[2]); //argv2 est de type chaine de carareadctère, ainsi conversion de argv[2] en entier de type off_t
    fd=open(argv[1],O_RDONLY); //ouverture en mode lecture
    if (fd==-1){
        raler("open");
    }
    //déplacer la tete du fichier pour se trouver à la position de l'entier.
    /*---? entier d'un chiffre ou de plusieurs?---*/
    if((lseek(fd,pos,SEEK_SET))==-1){ 
        raler("Erreur lors du déplacement de la tete de lecture");
    }

    if((read(fd,&chiffre,sizeof(int64_t)))==-1){
        raler("read");

    }
    else{
        printf("L'entier lu est:%ld\n", chiffre);

    }
    if (close(fd==-1)){
        raler("close");
    }
}


