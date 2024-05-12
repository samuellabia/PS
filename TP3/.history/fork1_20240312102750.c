#include <sys/types.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void raler (const char * msg) 
{
    perror (msg);
    exit (EXIT_FAILURE);
}


int main(){
    int pid_f;
    int pid_p;
    int raison;
    int v;



    switch(v=fork()){
        case -1:
        raler("fork");

        case 0: //cas du fils

        case default: //cas du père 






    }


}