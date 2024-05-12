#include <stdio.h>
#include <stdlib.h>

int main(){

    int tab[4]={1,2,3,4};

    char* ptr=(char*) tab; //je crée  un pointeur sur un char à part
    printf("%d\n",*(ptr+7878267));

}