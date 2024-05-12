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

    d = opendir(".");
    if (d==NULL){
        raler("opendir");
    }

    while ((dir = readdir(d)) != NULL){
        if (dir->d_name!="." || dir->d_name!=".." ){
             printf("%s   \n",stbuf.st_mode, dir->d_name);
    }
    closedir(d);
    return(0);
}
}
