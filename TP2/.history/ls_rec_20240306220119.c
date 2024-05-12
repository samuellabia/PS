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
    struct stat stbuf; //varaible à utiliser pour appeler les constantes POSIX sur les types des fichiers
    d = opendir(cheminDossierCourant); //on lit le répertoire courant
    if (d==NULL){  
        raler("opendir"); //on teste l'erreur d'ouverture
    }
    char cheminFichier[256]; //taille du buffer qui va stocker les résultat de mes chaines PS/TP1/ en utilisant snprintf
   

    //début de la lecture
    while ((dir = readdir(d)) != NULL){
        if(dir->d_name!="." && dir->d_name!="..")
        {
            char* nomFichier=dir->d_name; //on va concaténer cette chaine avec le nom
            //int taille=sizeof(nomFichier);
            snprintf(cheminFichier,sizeof(cheminFichier),"%s/%s",cheminDossierCourant,nomFichier);
            //if ((nomFichier[0])!='.' && (nomFichier[1])!='.' ){
            
                //stat va analyser les noms concaténés.
                if (stat(cheminFichier,&stbuf)==-1){ //pour pouvooir accéder aux fichiers et répertoires
                    raler("stat");
                }
                else{
                    if (S_ISREG(stbuf.st_mode)){
                    //on concatène le nom du fichier avec le chemin en argument
                    printf("/%s\n",cheminFichier);
                    }
                    else{
                // snprintf(buffer,taille,"%s/ %s",cheminDossierCourant,nomFichier);

                    //je veux concaténer ces chainescheminDossierCourant+=dir->d_name; //le chemin augmente
                    printf("%s\n",cheminFichier);//on affiche le dossier courants
                    //on affiche ses fichiers
                    afficheFichiers(cheminFichier);
                    //on ajoute le dossier 
                    

                    //afficher récursivement les fichier

                } 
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
    afficheFichiers(argv[1]);

    
    
    
}
