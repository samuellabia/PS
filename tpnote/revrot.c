#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <ctype.h>

#define CHECK(op)       \
    do                  \
    {                   \
        if ((op) == -1) \
            raler(#op); \
    } while (0)


void raler(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    if (argc != 1 && argc != 3) //on est censé avoir soit un argument soit 3
    {
        fprintf(stderr, "Usage: %s entree sortie\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int entree, sortie; // fichiers
    int statut1, statut2, statut3; //statut pour wait

    int P1, P2, P3; //processus
    int T12[2], T23[2];

    /*TUBE 12 entre P1 et P2*/
    CHECK(pipe(T12));

    P1 = fork();

    switch (P1)
    {
    case -1:
        raler("fork P1");
        break;
    case 0:
        CHECK(close(T12[0])); //processus écrivain dans le pipe donc on ferme la partie lecture
        if (argc == 3) //je vérifie le nb d'arguments
        {
            CHECK(entree = open(argv[1], O_RDONLY)); //on ouvre alors le fichier entree puisqu'il est dnné en parametre
            dup2(entree,STDIN_FILENO); //notre entrée standard devient notre fichier entrée
            
        }

        //redirige sortie standard vers la partie écriture du tube
        dup2(T12[1], STDOUT_FILENO);
        execlp("rev", "rev", NULL);

        
        CHECK(close(T12[1])); //alors on ferme la partie écriture une fois terminé
        break;
    }

    /*TUBE 2*/
    CHECK(pipe(T23));

    P2 = fork();
    switch (P2)
    {
    case -1:
        raler("fork P2");
        break;
    case 0:
        //// P2 écrit dans T23 , donc on ferme le cote en lecture
        CHECK(close(T23[0]));

        // lecteur du tube T12, donc on ferme l'autre composante 

        CHECK(close(T12[1]));

        int nbCar;
        char c;

        while ((nbCar = (read(T12[0],&c,1))) > 0) //lecture octet par octets 
        {
            
            if(islower(c)){
                if(c+13<='z'){
                    c=c+13;

                }
                else{
                    c=c-13;

                }
            }
            else if (isupper(c)){
                if(c+13<='Z'){
                    c=c+13;

                }
                else{
                    c=c-13;

                }
            }
            else if(isdigit(c)){
                if(c+5<='9'){
                    c=c+5;
                }

                else{
                    c=c-5;
                }
            }

            if(write(T23[1],&c,1)==-1){
                raler("write");
            }   
    }

    if (nbCar == -1){
        raler("read  dans P2");
    }

    if (close(T12[0]) == -1){
        raler("close T12[0] dans P2");

    }
    if (close(T23[1]) == -1){
        raler("close T23[1] dans P2");

    }
    exit(0);
    }

//le père ferme le premier tube
    CHECK((T12[0]));
    CHECK(close(T12[1]));

    P3 = fork();
    switch (P3)
    {
    case -1:
        raler("fork P2");
        break;
    case 0:
        CHECK(close(T23[1]));
        if (argc == 3)
        {

            CHECK(sortie = open(argv[2],O_WRONLY| O_CREAT|O_TRUNC, 0666));
        }
        if (dup2(T23[0], STDIN_FILENO)== -1)
        {
            raler("dup 2 P3");
        }
        close(T23[0]);
        if (argc == 1)
        {
            execlp("cat", "cat", NULL);
        }
        break;
    }
    
    CHECK(close(T23[0]));  //le père ferme le dernier tube
    CHECK(close(T23[1]));

    // attend les fils
    CHECK(wait(&statut1));
    CHECK(wait(&statut2));
    CHECK(wait(&statut3));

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
    else if (WIFSIGNALED(statut1) || WIFSIGNALED(statut2) || WIFSIGNALED(statut3)) //si l'un des fils s'est terminé par un signal...
    {
        exit(2); //on retourne 2
    }
    else
    {
        exit(1);
    }
}