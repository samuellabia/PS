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

void afficheFichier(char*cheminDossierCourant){
    DIR *d;
    struct dirent *dir;
    struct stat stbuf;
    d = opendir(cheminDossierCourant); //on lit le répertoire courant
    if (d==NULL){
        raler("opendir"); //on teste l'erreur d'ouverture
    }
    char buffer[50]; //taille du buffer qui va stocker les résultat de mes chaines PS/TP1/ en utilisant snprintf
   

    //début de la lecture
    while ((dir = readdir(d)) != NULL){
        
         char* nomFichier=dir->d_name; //on va concaténer cette chaine avec le nom
         int taille=sizeof(nomFichier);
        if ((dir->d_name[0])!='.' && (dir->d_name[1])!='.' ){
            if (stat(dir->d_name,&stbuf)==-1){
                raler("stat");
            }
            if (S_ISREG(stbuf.st_mode)){
                snprintf(buffer,taille,"%s/ %s",cheminDossierCourant,nomFichier); //on concatène le nom du fichier avec le chemin en argument
                printf("/%s\n",buffer);
            }
            else{
                snprintf(buffer,taille,"%s/ %s",cheminDossierCourant,nomFichier);

                //je veux concaténer ces chainescheminDossierCourant+=dir->d_name; //le chemin augmente
                printf("%s\n",cheminDossierCourant);//on affiche le dossier courants
                //on affiche ses fichiers
                afficheFichier(cheminDossierCourant);
                //on ajoute le dossier 
                

                //afficher récursivement les fichiers

            } 

            } 
    }
    
    closedir(d);

}

int main(int argc,char * argv[]) {
    /*DIR *d;
    struct dirent *dir;
    struct stat stbuf*/; //varible à utiliser pour appelr les constantes POSIX sur les types des fichiers
    if (argc!=2){ //vu que la commande est ./ls_rec nomfichier
    printf("Nombre d'arguments incorrect");
    return 0; //on sort du programme
    }
    afficheFichier(argv[1]);

    
    //if chemin
    
    
}
