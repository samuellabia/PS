


//programme ls1 pour afficher les fichiers du répertoire courant

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

void raler (const char * msg)
{
    perror (msg);
    exit (EXIT_FAILURE);
}



int main(void) {
    DIR *d; 
    struct dirent *dir;
    d = opendir(".");
    if (d==NULL){
        raler("opendir");
    }

    while ((dir = readdir(d)) != NULL){
        if (dir->d_name!="." && dir->d_name!=".." )
             printf("%s\n", dir->d_name);
    }
    closedir(d);
    return(0);
}
