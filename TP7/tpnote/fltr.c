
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
    int tube1[2];
    int tube2[2];
    int p1, p2, p3;
    int fd1, fd2, fd3, statut1, statut2, statut3;
    int nbCar;
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s entree rebut sortie\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /*TUBE 1*/
    if (pipe(tube1) == -1)
    {
        raler("pipe");
    }

    // crée le premier processus:
    p1 = fork();
    if (p1 == -1)
    {
        raler("fork1");
    }

    else if (p1 == 0)
    {
        close(tube1[0]); // ferme le tube en lecture

        // on ouvre le fichier entree
        fd1 = open(argv[1], O_RDONLY | O_CREAT, 0666);
        if (fd1 == -1)
        {
            raler("open entree");
        }

        dup2(fd1, STDIN_FILENO);       // redirige son entrée standard vers entree
        dup2(tube1[1], STDOUT_FILENO); // rédirige sa sortie standard vers l'entrée.

        close(tube1[1]);                     // ferme l'entrée en lecture du tube
        close(fd1);                          // ferme le fichier
        execlp("tr", "tr", ".#", "01", NULL); // exécute la commande
        raler("execlp");

        // exécute le programme standard "tr" avec les arguments ".#" et "01"

        // redirige son entrée standard vers le fichier entree
        // redirige sa sortie standard vers le coté en écriture du tube T12
    }

    /*TUBE 2*/

    if (pipe(tube2) == -1)
    {
        raler("pipe 2");
    }

    p2 = fork();
    if (p2 == -1)
    {
        raler("fork 2");
    }
    else if (p2 == 0)
    {
        // lit ce qu'il y a dans l'extremite en lecture PROCESS LECTEUR
        close(tube1[1]); // on ferme  l'extremité en écriture
        char tampon[8];  // on a 8 octets de tampon
        fd2 = open(argv[2], O_WRONLY | O_CREAT, 0666);
        if (fd2 == -1)
        {
            raler("open 2");
        }

        // on lit l'extremité du tube1[0] en lecture
        while ((nbCar = read(tube1[0], tampon, sizeof(tampon))) > 0)
        {
            if (nbCar == -1)
            {
                raler("write");
            }
            else if (nbCar < 8)
            {
                raler("Write");
            }

            else if (tampon[0] == tampon[6])
            { // on écrit dans le fichier rebut
                // on l'ouvre en écriture

                if ((write(fd2, &tampon, nbCar))==-1)
                { // on écrit dans le fichier
                    raler("write");
                }
            }

            else
            {
                // on redirige la sortie stanrad vers le tube?
                // ou on écrit juste dans tube2[1]?

                close(tube2[0]); // on ferme l'extremité en lecture du tube2 car processus écrivain dans tube2

                write(tube2[1], &tampon, nbCar); // écrit dans l'extrémité en écriture du tube 2;
                // close(tube[2]) seulement une fois qu'on a fini la lecture donc pas ici !
            }
        }
        close(tube1[0]); // on ferme l'extrémité en lecture qu'on a utilisée
        close(fd2);      // on ferme ce fichier une fois qu'on an fini la lecture

        close(tube2[1]); //

        exit(0);
    }

    /*dans le père  ON FERME LE TUBE N 1*/

    close(tube1[1]);
    close(tube1[0]); // le père ferme le tube 1

    p3 = fork();
    if (p3 == -1)
    {
        raler("fork");
    }
    else if (p3 == 0)
    {

        // processu lecteur du tube2

        close(tube2[1]); //

        dup2(tube2[0], STDIN_FILENO); // on redirige l'entrée de la commande vers l'extrémité en lecture du tube
        // on ouvre fd3 en écriture
        fd3 = open(argv[3], O_WRONLY | O_CREAT, 0666);
        if (fd3 == -1)
        {
            raler("open");
        }
        dup2(fd3, STDOUT_FILENO); // rediriger la sortie vers ce ficgier

        close(tube2[0]);                  // on la ferme d-ès qu'on a fini.
        execlp("cat", "cat", "-n", NULL); //
        raler("execlp");
    }

    /*DANS LE PERE*/

    close(tube2[0]);
    close(tube2[1]);

    if (wait(&statut1) == -1 || wait(&statut2) == -1 || wait(&statut3) == -1)
    {
        raler("wait");
    }

    else
    {
        // si l'un des fils
        if (WIFEXITED(statut1) && WIFEXITED(statut2) && WIFEXITED(statut3))
        {
            exit(0);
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

    /*
      argv[1] : nom du fichier entree
      argv[2] : nom du fichier rebut
      argv[3] : nom du fichier sortie
    */

    /* à vous d'écrire le reste */
}
