#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#define AGE_MAX 120
#define ANNEE_MAX 20


typedef struct{
    int nb_crash;
    int gravite_indemne;
    int gravite_mort;
    int gravite_petitbobo;
    int gravite_grosbobo;
}Annee;


typedef struct{
    int type;
    int genre;
    int age;
    int gravite;
} Victime;

typedef struct chainon{
    Victime v;
    struct chainon* suivant;
} Chainon; 

typedef struct lvehicule{
    int purpose;
    int id_vehi;
    Chainon* victimes;
    struct lvehicule* suivant;
} Lvehicule;

typedef struct{
    int annee;
    int id_acc;
    Lvehicule* vehicules;
} Accident;

typedef struct arbre{
    Accident acdt;
    struct arbre* fg;
    struct arbre* fd;
    int eq;
} Arbre;

int lire_oui_non(char *prompt);

int lire_entier_borne(char * prompt,int min ,int max);

int run_year_data(char * nom_fichier);

void meilleur_annee_mort(Annee year_Data[ANNEE_MAX]);

void pire_annee_mort(Annee year_Data[ANNEE_MAX]);

void meilleur_annee_accident(Annee year_Data[ANNEE_MAX]);

void pire_annee_accident(Annee year_Data[ANNEE_MAX]);

void meilleur_annee_petitbobo(Annee year_Data[ANNEE_MAX]);

void pire_annee_petitbobo(Annee year_Data[ANNEE_MAX]);

void meilleur_annee_grosbobo(Annee year_Data[ANNEE_MAX]);

void pire_annee_grosbobo(Annee year_Data[ANNEE_MAX]);

void meilleur_annee_indemne(Annee year_Data[ANNEE_MAX]);

void pire_annee_indemne(Annee year_Data[ANNEE_MAX]);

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

typedef struct chainonage{
    Age data;
    struct chainonage *suivant;
    int age;
}Chainonage;

Chainonage *creationChainon(int age);

Chainonage* insertionCroissante(Chainonage** pliste, int age);

int age_maximum(Chainonage *pliste);

float calcul_total_femme(Chainonage* pliste, int min, int max);

int nombre_total_victimes(Chainonage* pliste, int filtre_genre, int filtre_type, int min, int max);

void AffichageStats(Chainonage* pliste, int comparaison, int filtre_genre, int filtre_type, int min, int max);

void libere_liste(Chainonage** pliste);


int run_crash_data(char * nom_fichier);

int min1(int a, int b);
int min2(int a,int b,int c);
int max1(int a,int b);
int max2(int a,int b,int c);
Arbre* RD(Arbre* a);
Arbre* RG(Arbre* a);
Arbre* DRD(Arbre* a);
Arbre* DRG(Arbre* a);
Arbre* equilibre(Arbre* a);
Arbre* creationAVL(int annee, int id);
Chainon* creationVictime(Victime vic);
Chainon* insertionVictime(Chainon* LVictime, Victime vic);
Lvehicule* creationVehicule(int vehicule_id, int purpose);
Lvehicule* insertionVehiculeEtVictime(Lvehicule* Vliste, int vehicule_id, int purpose, Victime vic);
Arbre* ajouter(Arbre* a, int vehicule_id, int purpose, Victime vic);
Arbre* insertionAVL(Arbre* a, int annee, int crash_id, int vehicule_id, Victime v, int purpose, int* h);
void afficheInfixe(Arbre * a);
int rechercheNoeud(Arbre *a,int annee, int crash_id);
Arbre* affectationNoeud(Arbre* a, int annee, int crash_id);
void texteAfficherGenre(int genre, char* texte);
void texteAfficherType(int type, int genre,char* texte);
void texteAfficherSeverite(int severite, char* texte);
void texteAfficherRaison(int purpose, char* texte);
void libere_victimes(Chainon** victimes);
void liberer_vehicules(Lvehicule** vehicules);
void liberer_tout(Arbre** a);
