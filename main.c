#include "main.h"

int main(int argc, char ** argv){
    int choix;
    int c;
    char nom_fichier[100];
    if(argc!=3){
        printf("probleme d'execution\n");
        exit(1);
    }
    strcpy(nom_fichier, argv[2]);

    if(strcmp(argv[1],"year_data")==0){
        run_year_data(nom_fichier);
    }

    if(strcmp(argv[1],"age_data")==0){
        run_age_data(nom_fichier);
    }

    if(strcmp(argv[1],"crash_data")==0){
        run_crash_data(nom_fichier);
    }
}
