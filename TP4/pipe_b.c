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
    int raison; // variable utilisée par wait

    // message à transmettre
    char msg[] = "Je suis le père et je transmets ce message à mon fils"; // attention à ne pas écrire char* message=""
    char recu[4096];
    int pid;

    int tube[2]; // tube avant le fork
    if ((pipe(tube)) == -1)
    {
        raler("pipe");
    }

    pid = fork(); // on crée le processus fils
    switch (pid)
    {
    case -1:
        raler("fork");
        break;

    case 0:

        if (close(tube[0]) == -1)
        {

            raler("close tube[0]");
        }

        if (write(tube[1], msg, sizeof(msg))== -1)
            {
                raler("write");
            }
        if (close(tube[1]) == -1)
        {

            raler("close tube[1]");
        }

        exit(0);
        break;

    default:
        if (close(tube[1]) == -1)
        {

            raler("close tube[1]");
        }

        if (read(tube[0], recu, sizeof(recu)) == -1)
        {
            raler("read");
        }

        printf("%s\n",recu);
        if (close(tube[0]) == -1)
        {

            raler("close tube[0]");
        }

        //wait(&raison);

        if (wait(&raison) == -1)
        {
            raler("wait");
        }
        else
        {
            if (WIFEXITED(raison)) //on vérifie jusqte 
            {
                printf("exit(%d)\n ", WEXITSTATUS(raison));
            }
            else if (WIFSIGNALED(raison))
                printf("signal % d\n ", WTERMSIG(raison));
            else
                printf("autre raison\n");
        }

    }
}
