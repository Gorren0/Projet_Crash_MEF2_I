#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#define AGE_MAX 120

int run_year_data(char * nom_fichier);

typedef struct{
    int nb_crash;
    int severity_safe;
    int severity_dead;
    int severity_hurtlittle;
    int severity_hurtbig;
}Annee;

int run_age_data(char * nom_fichier);

typedef struct{
    int h_pieton;  
    int f_pieton;
    int h_passager;
    int h_conducteur;
    int f_passager;
    int f_conducteur;
    int nd;   
}Age;

typedef struct chainon{
    Age data;
    struct chainon *suivant;
    int age;
}Chainon;



Chainon *creationChainon(int age);

Chainon* insertionCroissante(Chainon** pliste, int age);

int age_maximum(Chainon *pliste);

float calcul_total_femme(Chainon* pliste, int min, int max);

int nombre_total_victimes(Chainon* pliste, int filtre_genre, int filtre_type, int min, int max);

void AffichageStats(Chainon* pliste, int comparaison, int filtre_genre, int filtre_type, int min, int max);

void free_liste(Chainon** pliste);

