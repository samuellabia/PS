#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>


int main(int argc, char* argv[]){
     //la commande doit prendre un seul argument, un fichier
    if (argc!⁼2){
        printf("Nombre d'arguments incorrects");
    }
    else{
        //récupére le nom du fichier
        const char *fichier_nom=argv[1];
        struct stat *stbuff=malloc(sizeof(struct stat));
        if (stat(fichier_nom, stbuff)==-1){
            raler("stat");
        }
        printf("UID");
        printf("GID");

        

    }

}