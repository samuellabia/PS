//programme ls1 pour afficher les fichiers du répertoire courant

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}



int main(void) {
    DIR *d; 
    struct dirent *dir;
    d = opendir("."); //le rép courant
    if (d==NULL){
        raler("opendir");
    }

    while ((dir = readdir(d))!= NULL){ //lister toutes les entrées du répertoire 
        if ((dir->d_name[0]!='.') && (dir->d_name[1])!='.' ){
             printf("%s\n", dir->d_name);
        }
    }
    closedir(d);
    return(0);
}
