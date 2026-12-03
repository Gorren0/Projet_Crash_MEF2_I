#ifndef year_data
#define year_data

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

int run_year_data(char * nom_fichier);

typedef struct{
    int nb_crash;
    int severity_safe;
    int severity_dead;
    int severity_hurtlittle;
    int severity_hurtbig;
}Annee;

#endif
