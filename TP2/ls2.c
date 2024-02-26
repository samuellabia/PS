#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}



int main(void) {
    DIR *d;
    struct dirent *dir;
    struct stat stbuf;

    d = opendir("."); //on lit le répertoire courant
    if (d==NULL){
        raler("opendir"); //on teste l'erreur d'ouverture
    }

    while ((dir = readdir(d)) != NULL){
        if ((dir->d_name[0])!='.' && (dir->d_name[1])!='.' ){
             printf(" %ld   %s   \n",stbuf.st_mode, dir->d_name);
    }
    }
    closedir(d);
    return(0);
}
