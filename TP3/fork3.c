#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>


void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}
int main(int argc, char* argv[]){
    if (argc!=2){
        printf("Nombre d'arguments différents de 2");
    }

    int pid,fd;
    int raison;
    //on ouvre le fichier en lecture 
    fd=open(argv[1],O_RDONLY);
    if (fd==-1){
        raler("open");
    }
    char tampon[4096];
    int carFils=0;
    int carPere=0;

    //on crée les processus 
    switch(pid=fork()){
        case -1:
        raler("fork");

        case 0:
        
        /*if (read(fd,tampon,sizeof(tampon))==-1){
            raler("read");
        }*/
        while((carFils=(read(fd,tampon,sizeof(tampon))))>0){ //on lit les caractères de ce fichier qu'on place dans  le tampon
            if (write(1,tampon,carFils)==-1){ //1 est le descripteur de la sortie standard. on écrit sur la sortie standard
                raler("write");
            }
        
        }
        if (carFils==-1){
                raler("read");
            }
        /*if (close(fd)==-1){
            raler("close Fils");
        }*/

        default:  
        while((carPere=(read(fd,tampon,sizeof(tampon))))>0){
            if (write(1,tampon,carPere)==-1){
                raler("write");
            }
        

        }


        if (carPere==-1){
                raler("read");
        }
        
        if (wait(&raison)==-1){
            raler("wait");
        }
        else{
            if ( WIFEXITED ( raison )){
                printf ( "exit(%d)\n " , WEXITSTATUS ( raison )) ;

            }
            else if ( WIFSIGNALED ( raison ))
                printf ( "signal % d\n " , WTERMSIG ( raison )) ;
            else
                printf ( "autre raison\n" ) ;

            }


        if (close(fd)==-1){
            raler("close Pere");
        }
    
    return 0;

} //fork 

}