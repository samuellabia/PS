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

//fonction auxiliaire pour transformer accéder aux valeurs de st_mode 
char *perm(mode_t mode) {
    static char perms[10];
    perms[0] = mode & S_IRUSR ? 'r' : '-';
    perms[1] = mode & S_IWUSR ? 'w' : '-';
    perms[2] = mode & S_IXUSR ? 'x' : '-';
    perms[3] = mode & S_IRGRP ? 'r' : '-';
    perms[4] = mode & S_IWGRP ? 'w' : '-';
    perms[5] = mode & S_IXGRP ? 'x' : '-';
    perms[6] = mode & S_IROTH ? 'r' : '-';
    perms[7] = mode & S_IWOTH ? 'w' : '-';
    perms[8] = mode & S_IXOTH ? 'x' : '-';
    perms[9] = '\0'; 
    return perms;
}


int main(void) {
    DIR *d;
    struct dirent *dir;
    struct stsat stbuf; //la variable que 

    d = opendir("."); //on lit le répertoire courant
    if (d==NULL){
        raler("opendir"); //on teste l'erreur d'ouverture
    }

    while ((dir = readdir(d)) != NULL){
        if ((dir->d_name[0])!='.' && (dir->d_name[1])!='.' ){
            if (stat(dir->d_name,&stbuf)==-1){
                raler("stat");
            }
            printf(" %s   %s   \n",perm(stbuf.st_mode), dir->d_name);
    }
    }
    closedir(d);
    return(0);
}
