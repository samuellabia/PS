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

void afficheFichiers(char*cheminDossierCourant){
    DIR *d;
    struct dirent *dir;
    struct stat stbuf; 
    d = opendir(cheminDossierCourant); //on lit le répertoire courant
    if (d==NULL){  
        raler("opendir"); //on teste l'erreur d'ouverture
    }
    char cheminFichier[256]; //taille du buffer qui va stocker les résultat de mes chaines PS/TP1/ en utilisant snprintf
   

    //début de la lecture
    while ((dir = readdir(d)) != NULL){
        if(strcmp(dir->d_name,".")!=0 && strcmp(dir->d_name,"..")!=0)
        {
            char* nomFichier=dir->d_name; //nom de l'entrée dans le répertoire

            //on le concatène avec le nom du dossier Courant avec le nom du fichier : régulier ou pas
            snprintf(cheminFichier,sizeof(cheminFichier),"%s/%s",cheminDossierCourant,nomFichier);
            //j'écris dans cheminFichier, sizeof-1 caractères avec le dernier caractère de fin de chaine, le format cheminDossierCouant/nomFichier

                //stat va analyser les noms concaténés.
                if (stat(cheminFichier,&stbuf)==-1){ //pour pouvoir accéder aux fichiers et répertoires
                    raler("stat");
                }
                printf("/%s\n",cheminFichier);
                else{
                    /*if (S_ISREG(stbuf.st_mode)){
                    //on concatène le nom du fichier avec le chemin en argument
                    
                    }
                    else{
                // snprintf(buffer,taille,"%s/ %s",cheminDossierCourant,nomFichier);

                    //je veux concaténer ces chainescheminDossierCourant+=dir->d_name; //le chemin augmente
                    printf("%s\n",cheminFichier);//on affiche le dossier courants
                    //on affiche ses fichiers*/
                    if (S_ISDIR(stbuf.st_mode)){
                        afficheFichiers(cheminFichier);
                    //on ajoute le dossier 

                    }
                    
                    

                    //afficher récursivement les fichier

                } 
                }
                

            } 
    }
    
    closedir(d);

}

int main(int argc,char * argv[]) {
    if (argc!=2){ //vu que la commande est ./ls_rec nomfichier
    printf("Nombre d'arguments incorrect");
    exit(1); //on sort du programme
    }
    afficheFichiers(argv[1]);
}
