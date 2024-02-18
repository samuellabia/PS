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

int main(int argc,char* argv[]){
    int64_t entier; //chiffres de l'entier à lire dans le fichier
    off_t pos; //la position de l'entier à lire qui sera donnée en argument
    int fd; //le fichier ou écrire
    off_t taille; //taille du fichier à lire pour éviter les cas d'érreurs
    int64_t zero=0;


    if (argc!=4){ //la commande se
        raler("Nombre d'arguments incorrect");
    }
    entier=atoi(argv[3]);//on convertit le troisème argument en entier
    pos=atoll(argv[2]); //argv2 est de type chaine de caractère, ainsi conversion de argv[2] en entier de type off_t
    fd=open(argv[1],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture, sinon création du dit fichier
    if (fd==-1){
        raler("open");
    }
    //déplacer la tete d'écriture dans le fichier
        //pour ce faire, connaitre la taille du fichier
    taille=lseek(fd,0,SEEK_END);

    lseek(fd,pos,SEEK_SET);
    if (lseek(fd,pos,SEEK_SET)==-1){//
        raler("lseek");
    }
    if (write(fd, &entier, sizeof(int64_t)) != sizeof(int64_t))
    {
        raler("Erreur lors de l'écriture dans le fichier");
    }

    if (pos>=taille){
        write(fd,&zero,sizeof(int64_t));

    }
    else{
        write(fd,&entier,sizeof(int64_t));
    }
    
    if (close(fd)==-1){
        raler("close");
    }
    }
        
                

