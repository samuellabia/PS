#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/wait.h>
/* vous n'avez normalement pas besoin de plus */

/* gestion des erreurs */
void raler(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}
#define CHECK(op)       \
    do                  \
    {                   \
        if ((op) == -1) \
            raler(#op); \
    } while (0)

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s entree rebut sortie\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    /*
      argv[1] : nom du fichier entree
      argv[2] : nom du fichier rebut
      argv[3] : nom du fichier sortie
    */

    /* à vous d'écrire le reste */
    int rebut, entree, sortie,T12[2],T23[2],nbCar;
    pid_t P1,P2,P3;
    char texte[4096]; 
    
    /*TUBE 1*/
    if (pipe(T12)==-1){
        raler("pipe T12");
    }
    //on crée les processsus P1 et P2

    P1=fork();
    if (P1==-1){
        raler("fork P1");

    }
    else if(P1==0){

    //redirige son entrée standard vers le fichier entree
       entree=open(argv[1],O_RDONLY|O_CREAT,0666); //on ouvre le fichier d'abord en lecture 
       if (entree==-1){
        raler("open entree");
       }

        
       if(dup2(entree,0)==-1){ //l'entree standard 0  devient un synomnyme de entree
 
        raler("dup2 entree P1")
       }


    //redirige sa sortie standard vers le coté en écriture du tube T12*/ donc il écrit dans T12
       
       close(T12[0]); //on ferme celui en lecture

       if (dup2(T12[1],1)==-1){
        raler("dup2 T12 P1");
       }

       if (close(T12[1])==-1){
        raler("close T12[1]")
       };


        //on ferme en suite
       if (close(entree)==-1){
        raler("close entree")
       }

        //3exécute tr avec ".#"" et "01"
        excelp("tr","tr",".#","01");


    }

    P2=fork();
    if (P2==-1){
        raler("fork P2");
    }

    else if (P2==0){
        //lit des données à partir du coté en lecture du tube T12
        if(close(T12[1])){
            raler("close T12 P2");
        }//on ferme le cote d'ecriture


    while(nbCar=read(T12[0],texte,sizeof(texte))>0){ //on fait une lecture

        }; 


        //écrit des données soit dans le coté en écriture du tube T23 , soit dans le fichier rebut
        //le format des données et le critère de décision sont décrits en détail ci-dessous



    }




}
 //3fichiers 
