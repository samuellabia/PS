#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <ctype.h>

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


int  main(int argc,char* argv[]){
    int statut1,statut2,statut3,T12[2],T23[2];
    char* entree=NULL;
    char* sortie=NULL;

    if (argc!=1 && argc!=3){
        fprintf(stderr,"Usage ");
    }

    if (argc==3){
        entree=argv[1];
        sortie=argv[2];

        CHECK(open(entree,O_RDONLY));
        CHECK(open(sortie,O_WRONLY|O_CREAT|O_TRUNC,0666));


    }



    //TUBE 1

    CHECK(pipe(T12));
    CHECK(fork());

    /*switch(){

    }*/
    




   

   //TUBE 2
   CHECK(pipe(T23));





















    close(T23[0]); // ferme le deuxième tube
    close(T23[1]);

    // attend les fils
    wait(&statut1); //wait retourne le pid du fils qui s'est retourné
    wait(&statut2);
    wait(&statut3);

    if (WIFEXITED(statut1) && WIFEXITED(statut2) && WIFEXITED(statut3))
    {

        if (WEXITSTATUS(statut1) == 0 && WEXITSTATUS(statut2) == 0 && WEXITSTATUS(statut3) == 0)
        {
            exit(0);
        }
        else
        {
            exit(1);
        }
    }
    else if (WIFSIGNALED(statut1) || WIFSIGNALED(statut2) || WIFSIGNALED(statut3))
    {
        exit(2);
    }
    else
    {
        exit(1);
    }

}