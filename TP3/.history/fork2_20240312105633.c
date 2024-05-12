#include <sys/types.h>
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
