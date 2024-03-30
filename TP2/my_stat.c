#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>


void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}

int main(int argc, char* argv[]){
     //la commande doit prendre un seul argument, un fichier
    if (argc!=2){
        printf("Nombre d'arguments incorrects");
    }
    else{

        //récupère le nom du fichier
        const char *fichier_nom=argv[1];
        struct stat stbuf;
        if (stat(fichier_nom, &stbuf)==-1){
            raler("stat");
        }
        //proprio
        printf("UID: %d\n" ,stbuf.st_uid);
        //groupe
        printf("GID: %d\n",stbuf.st_gid);
        //taille
        printf("File size : %ld octets\n " ,stbuf.st_size);
        //type 

        if ((S_ISDIR (stbuf.st_mode))){
            printf( "Type : Répertoire\n" );
        }
        if (S_ISREG (stbuf.st_mode)){
            printf("Type : Régulier\n");
        }
        //mode en octal
        printf("Mode : %o\n",stbuf.st_mode & 0777);

        

    }

}