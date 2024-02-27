#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}


int main(int argc,char * argv[]) {
    DIR *d;
    struct dirent *dir;
    struct stat stbuf; //varible à utiliser pour appelr les constantes POSIX sur les types des fichiers
    if (argc!=2){ //vu que la commande est ./ls_rec nomfichier
    printf("Nombre d'arguments incorrect");
    return 0; //on sort du programme
    }

    d = opendir(argv[1]); //on lit le répertoire courant
    if (d==NULL){
        raler("opendir"); //on teste l'erreur d'ouverture
    }
    //char buffer[50]; //taille du buffer qui va stocker les résultat de mes chaines
    //char* chemin=argv[1]; //on va concaténer cette chaine avec le nom
    //int tailleChemin=sizeof(chemin);
    //if chemin

    while ((dir = readdir(d)) != NULL){
        if ((dir->d_name[0])!='.' && (dir->d_name[1])!='.' ){
            if (stat(d,&stbuf)==-1){
                raler("stat");
            }
            if (IS_REG(stbuf.st_mode)){
                snprintf(buffer)
                printf("/%s\n",dir->d_name);
            }
            else{
                //afficher récursivement les fichiers

                printf("argv[1]%s\n",dir->)

            } 

            } 
    }
    
    closedir(d);
    return(0);
}
