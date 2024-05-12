#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>



void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}


void cherche_chaine(char* texte,char* cheminDossierCourant){
    int trouve=0; //variable qui servira à l'affichage du fichier
    //le texte à trouver ou pas s'il n'existe pas 
    ssize_t n ; //pour appeler  la fonction read 
    //le dossier dans lequel effectuer une recherche récursive
    DIR *rep; //pour ouvrir le répertoire et lire ses entrées
    struct dirent *repertoire; //obtenir des informations sur chaque entrée de répertoire
    struct stat infos; //les informations du fichier à lire, régulier ou non

    rep=opendir(cheminDossierCourant);

    int fichier_regulier; //ourvrir le fichier à lire
    char cheminFichier[256]; //chemin du fichier à afficher récursivement avec le nom du fichier et le cheminDossierCourant


    //pour  le texte 
    int taille_texte=strlen(texte);
    repertoire=readdir(rep);
    while(repertoire!=NULL){ 
        if(strcmp(repertoire->d_name,".")!=0 && strcmp(repertoire->d_name,"..")!=0) //on ignore les dossiers . et ..
        {
            char* nomFichier=repertoire->d_name;
            //on concaténne pour obtenir le chemin complet du fichier
            snprintf(cheminFichier,sizeof(cheminFichier),"%s/%s",cheminDossierCourant,nomFichier); //ici nomFichier ets le nom d'un fichier régulier ou d'un répertoire
            //on appelle stat pour savoir s'il s'agit d'un fichier ou d'un répertoire
            if((stat(cheminFichier,&infos))==-1){
                raler("stat"); 
            }

            if(S_ISREG(infos.st_mode)){ 
                //cas fichier régulier
                fichier_regulier=open(cheminFichier,O_RDONLY);
                if(fichier_regulier==-1){
                    raler("open");
                }
                //on stocke la taille du texte et on crée un tableau pour le buffer

                char buffer[4096]; //on essaiera de lire caractère par caractère car par blocs il se peut que l'on ait bien le mot sans le lire car il ne sera pas à une position mutiple de taille_texte

                //si la lecture se passe mal
                n=read(fichier_regulier,&buffer,sizeof(buffer)); //le  tableau lui-meme contient l'adresse du 1 er élément or ici buffer a une taille de 1 donc cela ne change rien
                if (n==-1){
                    raler("read");
                }
                //boucle de lecture et de comparaison
                //int index=0; //position des caractères lus dans le fichier
                while(n>0){ //tant qu'on a pas fini la lecture du fichier
                    if (strstr(buffer,texte)!=NULL){ //si les deux chaines sont égales
                        trouve=1; // pas besoin d'aller plus loin
                        
                        break;
                    }
                    //la taille de l'index augmente
                    index++;
                }
                close(fichier_regulier); //on ferme le fichier
                if (trouve==1){
                    printf("%s\n",cheminFichier);

                }

                //on vérifie la valeur de trouvé


                

            //on lit le fichier

            } 
            else{
                //on modifie le nom du dossier courant pour contenir le chemin du dossier du début

                cherche_chaine(texte,cheminFichier); //on appelle récursivement la méthode


            }

        }
    }
    closedir(rep);

}


int main(int argc, char* argv[]){
    //en premier on vérifie si le nb d'argument est correct
    if (argc!=3){
        printf("Nombre d'arguments incorrect, différent de 3");
        exit(1);

    }
    cherche_chaine(argv[1],argv[2]); //on appelle la fonction
    return 0;

}