#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

// ps eaux | grep "ˆ<nom>" | wc -l

void raler(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Au moins %d arguments, dont votre nom ", 2);
    }

    int tube1[2], tube2[2];
    int pid1, pid2, pid3;

    // on doit avoir au total 2 tubes

    /*TUBE 1 */
    if (pipe(tube1) == -1)
    {
        raler("pipe1");
    }

    pid1 = fork(); // crée le premier fils
    switch (pid1){
        case -1:
            raler("fork1");
            break;
        case 0:
            //n écrit dans le tube
        // FERMER TOUTES LES ENTREES INUTILES
        close(tube1[0]);
        // close(tube2[0]);

        dup2(tube1[1], STDOUT_FILENO); // on écrit normalement sur la sortie standard
        close(tube1[1]);
        execlp("ps", "ps", "eaux", NULL);
        break;

    }

/*TUBE 2*/

    if (pipe(tube2) == -1)
    {
        raler("pipe2");
    }

    pid2 = fork();
    switch (pid2)
    {
    case -1:
        raler("fork");
        break;
    case 0:
        // lecteur num 1
        close(tube1[1]);
        close(tube2[0]); //fermer tous les paramètres inutiles  pour ce processus
        //close(tube2[1]); non car on doitrediriger la sortie standard vers cette entrée

        dup2(tube1[0], STDIN_FILENO); // son entrée standard est l'ectremite en lecture du tube 1
        close(tube1[0]);
        dup2(tube2[1], STDOUT_FILENO); //sa sortie standard est l'estremté en écriture su tube n 2
        close(tube2[1]);
                               // ensuite on ferme l'entrée ici ?
        execlp("grep", "grep", argv[1], NULL); // il exécute sa commande

        // close(tube[0]); // avant de fermer, rediriger sa lecture vers un autre élément du tube2?
         // faire en sorte que la sortie stanrard  pointe vers tube2[1]


        // exit(0); pas c'exit car on devra rédiriger son contenu?
        // mais il écrit aussi dans la sortie standard

        /* //écrivain num 2
         close(tube2[0]);
         dup2(tube2[1],STDOUT_FILENO);
         close(tube2[1]);
         */
    }

    close(tube1[0]);
    close(tube1[1]); //le père ferme directement le tube avant de créer le troisème processus. 



    pid3 = fork(); // lecteur num 2 dernier wc
    switch(pid3){
        case -1:
            raler("fork3");
            break;
        case 0:
            close(tube2[1]);

            dup2(tube2[0], STDIN_FILENO); // son entrée devient l'extremite en lecture du tube2
            close(tube2[0]);
            execlp("wc", "wc", "-l", NULL);
            break;


    }
    
    
    
     //le père attend la fin des deux premiers processus
    
    close(tube2[0]);
    close(tube2[1]);

    wait(NULL);
    wait(NULL);
    wait(NULL);





    return 0;
}


