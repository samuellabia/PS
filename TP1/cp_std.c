#include <stdio.h>
#include <stdlib.h>
#include <time.h>       // for time()
#include <unistd.h>     // for sleep()

int  main (int argc,char *argv[]){
    //stime_t=time(NULL);
    if (argc!=3){

        fprintf(stderr,"Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }
    FILE *source=fopen(argv[1],"r");
    FILE *destination=fopen(argv[2],"w");

    //en utilisant fgetc et fputc
    if (source==NULL){
        perror("Erreur ouverture du fichier source");
        exit(EXIT_FAILURE);
        //fclose(source);

    }
    if (destination==NULL ){
        perror("Erreur de lecture du fichier destination");
        fclose(source);
        //fclose(destination);
        exit(EXIT_FAILURE);

    }
    int c;
    while((c=fgetc(source)) !=EOF){
        if(fputc(c,destination)==EOF){
                perror("Erreur lors de l'écriture du fichier");
                fclose(source);
                fclose(destination);
                exit(EXIT_FAILURE);
        }

     }

    printf("Copie réussie\n");
    fclose(source);
    fclose(destination);


    }
