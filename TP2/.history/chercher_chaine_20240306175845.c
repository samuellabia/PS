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


void cherche_chaine(char* cheminDossierCourant){
    //le texte à trouver ou pas s'il n'existe pas 
    char* texte= argv[1]; // qui est le premier argument après le nom du programme

    //le dossier dans lequel effectuer une recherche récursive
    DIR rep; //pour ouvrir le répertoire et lire ses entrées
    struct dirent *repertoire; //obtenir des informations sur chaque entrée de répertoire

    int fichier_regulier; //ourvrir le fichier à lire
    off_t taille_fichier; //valeur que renverra lseek pour lire le fichier jusqu'à sa fin

    struct stat infos; //les informations du fichier à lire, régulier ou non
    //quand on arrive à lire correctement le répertoire et garder les informations dans la structure repertoire
    while((repertoire=readdir(rep))!=NULL){
        //on appelle stat pour savoir s'il s'agit d'un fichier ou d'un répertoire
        if((stat(repertoire->d_name,&infos))==-1){
            raler(stat); 
        }

        if(S_ISREG(infos.st_mode)){ 
            //cas fichier régulier
            if(fichier_regulier=open(repertoire->d_name,O_RDONLY)){
                raler(open);
            } 
            //on ouvre le fichier en mode lecture
            //on doir lire des paquets de la taille du texte sinon on aura à incrémenter à chaque fois pour un caractère, ce qui prend beaucoup de temps
            taille_texte=strlen(texte); //on stocke la taille du texte et on crée un tableau pour le buffer
            char buffer[taille_texte]="";
            taille_fichier=lseek(fichier_regulier,0,SEEK_END);
            if (taille_fichier=-1){
                raler("lseek:calcul de la taille du fichier");
            } //on obtient la taille du fichier

            //si la lecture se passe mal
            if (read(fichier_regulier,buffer,taille_fichier)==-1){
                raler("read");
            }

            //on positionne la tete de lecture
            if (lseek(fichier_regulier,taille,SEEK_SET)==-1){
                raler("lseek:positionnement de la tete de lecture du fichier");
            }

            //boucle de lecture et de comparaison
            while(taille_fichier>0){
                taille_fichier-=taille_texte; //on lira des paquet de taille de texte
            
            }


        //on lit le fichier

        }
        //lire le fichier et chercher s'il contient la chaine
        printf("%s",repertoire->d_name); //on ne l'affiche que s'il contient la chaine 
        else{ 
            //cas dossier
            cherche_chaine(repertoire->d_name); //on appelle récursivement la méthode


        }

    }

}


int main(int argc, char* argv[]){
    //en premier on vérifie si le nb d'argument est correct
    if (argc!=3){
        printf("Nombre d'arguments incorrect, différent de 3");
        exit(1);

    }

    //UNE fois que la commande est bien écrite,
    


}