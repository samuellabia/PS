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
    
    //quand on arrive à lire correctement le répertoire et garder les informations dans la structure repertoire

    //pour  le texte 
    int taille_texte=strlen(texte);
    repertoire=readdir(rep);
    while(repertoire!=NULL){ 
        if(repertoire->d_name!="." && repertoire->d_name!="..") //on ignore les dossiers . et ..
        {
            //on appelle stat pour savoir s'il s'agit d'un fichier ou d'un répertoire
            if((stat(repertoire->d_name,&infos))==-1){
                raler("stat"); 
            }

            if(S_ISREG(infos.st_mode)){ 
                //cas fichier régulier
                fichier_regulier=open(repertoire->d_name,O_RDONLY);
                if(fichier_regulier==-1){
                    raler("open");
                } 
                //on ouvre le fichier en mode lecture
                //on doir lire des paquets de la taille du texte sinon on aura à incrémenter à chaque fois pour un caractère, ce qui prend beaucoup de temps
                //on stocke la taille du texte et on crée un tableau pour le buffer

                char buffer; //on essaiera de lire caractère par caractère car par blocs il se peut que l'on ait bien le mot sans le lire car il ne sera pas à une position mutiple de taille_texte 
                char* fenetre=malloc(taille_texte);
                if (fenetre == NULL) {
                    raler("malloc");
                }

                //si la lecture se passe mal
                n=read(fichier_regulier,&buffer,1); //le  tableau lui-meme contient l'adresse du 1 er élément or ici buffer a une taille de 1 donc cela ne change rien
                if (n==-1){
                    raler("read");
                }
                //boucle de lecture et de comparaison
                int index=0; //position des caractères lus dans le fichier
                while(n>0){ //tant qu'on a pas fini la lecture du fichier
                    fenetre[index%taille_texte]=buffer; //on remplit la fenetre de lecture de manière à avoir des indices 
                    if (strcmp(fenetre,texte)==0){ //si les deux chaines sont égales
                        trouve=1; // pas besoin d'aller plus loin
                        
                        break;
                    }
                    //la taille de l'index augmente
                    index++;
                }
                close(fichier_regulier); //on ferme le fichier
                if (trouve==1){
                    printf("%s\n",repertoire->d_name);

                }

                //on vérifie la valeur de trouvé


                

            //on lit le fichier

            } 
            else{ 
                //cas dossier
                cherche_chaine(texte,repertoire->d_name); //on appelle récursivement la méthode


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

    //UNE fois que la commande est bien écrite,
    
return 0;
;

}