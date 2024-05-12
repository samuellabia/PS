#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

void raler(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

int main()
{
    char msg1[] = "Je suis le fils 1 et je transmets ce message à mon frère";
    char recu[4096];
    int fils1;
    int fils2;

    int statut1;
    int statut2;

    int tube[2]; // on crée le tube avant le fork
    if (pipe(tube) == -1)
    {
        raler("pipe");
    }

    fils1 = fork();
    // 2 forks on crée deux processus fils

    switch (fils1)
    {
    case -1:
        raler("fork");
        break;
    case 0:

        close(tube[0]); // ferme l'extrémité en lecture puisque ce processus va  écrire
        write(tube[1], msg1, sizeof(msg1));
        close(tube[1]); // on ferme le descripteur qu'on vient d'utiliser

        exit(0);
        break;
    }

    fils2 = fork();

    switch (fils2)
    {
    case -1:
        raler("fork");
        break;

    case 0:
        close(tube[1]);
        read(tube[0], recu, sizeof(recu)); // revoir fonctions read et writes
        printf("%s\n", recu);              // il affiche le message recu

        close(tube[0]); //on ferrme l'extremite utilisée
        exit(0);
        break;
    }

    close(tube[0]); //qu'on le ferme ou pas cela ne change rien 
    close(tube[1]); //qu'on le ferme oupas cela n'affecte pas le programme mais bonne pratique
    if (waitpid(fils1, &statut1, 0) == -1)
    {
        raler("wait fils 1");
    }

    if (waitpid(fils2, &statut2, 0) == -1)
    {
        raler("wait fils2");
    }

    else
    {
        if (WIFEXITED(statut1))
        {
            printf("exit(%d)\n ", WEXITSTATUS(statut1));
        }
        if (WIFEXITED(statut2))
        {
            printf("exit(%d)\n ", WEXITSTATUS(statut2));
        }

        else if (WIFSIGNALED(statut2))
            printf("signal % d\n ", WTERMSIG(statut2));

        else if (WIFSIGNALED(statut1))
            printf("signal % d\n ", WTERMSIG(statut1));

        else
            printf("autre raison\n");
    }
    printf("Le code de retour de mes fils sont:%d  %d\n", statut1, statut2);

    return 0;
}