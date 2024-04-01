#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

/*ps eaux > toto ; grep "^$1 " < toto > /dev/null && echo "$1 est connecté"*/

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}

int main(int argc,char* argv[]){
    if (argc!= 2) { //juste pour se servir de argc sinon le compilateur rale
        printf("Nombre d'arguments différents de 2\n");
        return 1;
    }
    int fd,fd_dev,pid1,pid2; //descripteur du fichier toto à ouvrir et pid des processs à créer.

    fd=open(argv[1],O_WRONLY|O_CREAT|O_TRUNC,0666);//ouverture du fichier toto en mode écriture
    if (fd==-1){
        raler("open");
    }

    pid1=fork();
    switch(pid1){
        case -1:
            raler("fork");
            break;
        case 0:
            //on effectue  la redirection
            dup2(fd,STDOUT_FILENO); //la sortie standard est maintenant un synonyme du descripteur du fichier ouvert
            execlp("ps","ps","eaux",NULL); //commande 1 à exécuter
            if(close(fd)==-1){ //on ferme notre fichier
                raler("close");
            }

    }

    if(pid1>0){
        pid2=fork();
        switch(pid2){
            case -1:
                raler("fork n 2");
                break;
            case 0:
            //on réouvre le fichier en mode lecture?
                fd=open(argv[1],O_RDONLY);


            
                //rediriger l'entree standard vers le fichier toto
                //or toto était ouvert en écriture, l'ouvrir en lecture mtn? 
                dup2(fd,STDIN_FILENO); //on rédirige la sortie standard vers notre fichier ouvert en lecture
                execlp("grep","grep","^$1",NULL); //on exécute la commande.


                /*ON redirige toto vers dev/null donc normalement*/
                //ouvrir devnull en mode écriture
                fd_dev=open("/dev/null",O_WRONLY);
                
                dup2(fd_dev,fd);
                if (close(fd)==-1){ //tester les erreurs
                    raler("close fd grep");
                }
                break;
            default:
                wait(NULL); //on attend le fils1 et le fils2 
                wait(NULL);
                char echo[]="$1 est connecté\n";
                write(1,&echo,strlen(echo));


        }
    }






return 0;
}