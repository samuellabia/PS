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


    if (argc!=4){ //la commande de Dieu
        raler("Nombre d'arguments incorrect");
    }
    entier=atoi(argv[3]);//on convertit le troisème argument : entier à écrire
    pos=atoll(argv[2]); //argv2 est de type chaine de caractère, ainsi conversion de argv[2] en entier de type off_t
    fd=open(argv[1],O_WRONLY|O_CREAT,0666); //ouverture en mode écriture, sinon création du dit fichier
    if (fd==-1){
        raler("open");
    }

    //connaitre la taille du fichier
    taille=lseek(fd,0,SEEK_END);
    if(taille==-1){
        raler("lssek taille");
    }

    
    /*if (lseek(fd,pos,SEEK_SET)==-1){
        raler("lseek");
    }*/
    

    if (pos>=taille){//si la position est supérieure à la taille
        
        lseek(fd,taille,SEEK_SET); //on déplace la tete à la fin du fichier 
        while(pos>taille){ //on remplit le fichier avec des zéros tant que
            write(fd,&zero,sizeof(zero));
            taille+=sizeof(int64_t); //jusqu'à atteindre la dite position
        }

    }
    else{ //tant que la position est inférieure à la taille pas de souci
        if (lseek(fd,pos,SEEK_SET)==-1){//on déplace la tete  de lecture à la position donée
            raler("lseek positonnement");

        }
        if(write(fd,&entier,sizeof(int64_t))==-1){
            raler("write");

        }
        
    }
    
    
    if (close(fd)==-1){
        raler("close");
    }
    }
        
                

