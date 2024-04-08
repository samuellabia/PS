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

    /* à vous d'écrire le reste */
    int rebut, entree, sortie, T12[2], T23[2], statut1, statut2, statut3;

    ssize_t nbLus, nbEcrits, nbEcritsTube;
    pid_t P1, P2, P3;
    char bloc[8]; // blocs de 8 octets

    /*TUBE 12 entre P1 et P2*/
    if (pipe(T12) == -1)
    {
        raler("pipe T12");
    }

    P1 = fork();
    if (P1 == -1)
    {
        raler("fork P1");
    }
    else if (P1 == 0)
    {

        // redirige son entrée standard v entree
        entree = open(argv[1], O_RDONLY); // on ouvre le fichier d'abord en lecture
        if (entree == -1)
        {
            raler("open entree");
        }

        if (dup2(entree, STDIN_FILENO) == -1)
        { // l'entree standard 0  devient un synomnyme de entree

            raler("dup2 entree P1");
        }

        // redirige sa sortie standard vers le coté en écriture du tube T12*/ donc il écrit dans T12

        close(T12[0]); // on ferme celui en lecture

        if (dup2(T12[1], STDOUT_FILENO) == -1)
        {
            raler("dup2 T12 P1");
        }

        if (close(T12[1]) == -1) //on ferme l'extemite utilisée
        {
            raler("close T12[1]");
        };

    
        if (close(entree) == -1) //on ferme le fichier utilisé
        {
            raler("close entree");
        }

        // 3exécute tr avec ".#"" et "01"
        execlp("tr", "tr", ".#", "01", NULL);
    }

    /*TUBE 2*/

    if (pipe(T23) == -1)
    {
        raler("pipe T23");
    }

    P2 = fork();
    if (P2 == -1)
    {
        raler("fork P2");
    }

    else if (P2 == 0)
    {

        rebut = open(argv[2], O_WRONLY | O_CREAT, 0666); // on ouvre le fichier en mode écriture
        if (rebut == -1)
        {
            raler("open rebut");
        }
        //P2 lit des données à partir du coté en lecture du tube T12
        if (close(T12[1])) //donc il ferme le cote en écritur
        {
            raler("close T12 P2");
        } // on ferme le cote d'ecriture

        // P2 écrit dans T23 , donc on ferme le cote en lecture
        if (close(T23[0]) == -1)
        { // on ferme l'extremite en lecture
            raler("close T23 P2");
        }

        while ((nbLus = (read(T12[0],bloc,sizeof(bloc)))) > 0)//on lit des blocsde 8 octets
        { // on fait une lecture
            // écrit des données soit dans le coté en écriture du tube T23 , soit dans le fichier rebut
            if (nbLus == -1)
            {
                raler("read  dans P2");
            }
            if (nbLus<8){
                exit(EXIT_FAILURE);

            }
            if (bloc[0] == bloc[6])
            {
                // on écrit dans le fichier rebut
                nbEcrits = write(rebut, bloc, nbLus);
                if (nbEcrits == -1)
                {
                    raler("write rebut");
                }
            }

            else
            {
                nbEcritsTube = write(T23[1], bloc, nbLus);
                if (nbEcritsTube == -1)
                {
                    raler("write T23");
                }
            }
        }
        // fermer le cote utilisé du T12
        if (close(T12[0]) == -1)
        {
            raler("close T12[0] P2");
        }
        if (close(T23[1]) == -1)
        { // on ferme le coté utilisé du T23
            raler("close T12[0] P2");
        }

        exit(EXIT_SUCCESS);
    }

    close(T12[1]); // le père ferme le tube T12
    close(T12[0]);

    P3 = fork();
    if (P3 == -1)
    {
        raler("fork P3");
    }

    else if (P3 == 0)
    {
        sortie = open(argv[3], O_WRONLY | O_CREAT, 0666); // on ouvre le fichier sortie
        if (sortie == -1)
        {
            raler("open sortie");
        }

        /*e processus P3 :
– exécute le programme standard "cat" avec l’argument "-n"
– redirige son entrée standard vers le coté en lecture du tube T23
– redirige sa sortie standard vers le fichier sortie*/
        close(T23[1]);

        dup2(T23[0], STDIN_FILENO);  // redirection entre standard
        dup2(sortie, STDOUT_FILENO); // redir sortie std

        close(T23[0]);
        close(sortie);

        execlp("cat", "cat", "-n", NULL);
    }

    close(T23[0]); // ferme le deuxièeme tube
    close(T23[1]);
    wait(&statut1); // attend  ses fils
    wait(&statut2);
    wait(&statut3);

    if (WIFEXITED(statut1) && WIFEXITED(statut2) && WIFEXITED(statut3))
    {

        if (WEXITSTATUS(statut1)==0 && WEXITSTATUS(statut2)==0 && WEXITSTATUS(statut3)==0 ){
            exit(0);
        }
        else{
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