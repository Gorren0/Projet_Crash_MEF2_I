#include "main.h"

int run_year_data(char * nom_fichier){
    printf(" nom : %s \n",nom_fichier);
    Annee a;
    a.nb_crash=0;
    a.gravite_indemne=0;
    a.gravite_mort=0;
    a.gravite_grosbobo=0;
    a.gravite_petitbobo=0;
    Annee year_Data[20];
    for(int i=0; i<20 ;i++){
        year_Data[i]=a;}
    int annee, collision_id, tmp, tmp_gravite;
    char temps[1000];
    FILE*f = fopen(nom_fichier,"r");
    if(f == NULL){
        printf("erreur");
        exit(5);
    }
    
    fgets(temps,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&tmp,&tmp,&tmp,&tmp_gravite,&tmp,&tmp,&tmp)==9){
        if(tmp_gravite == 1){
                year_Data[annee-2005].gravite_indemne++;
        } else if(tmp_gravite == 2){
                year_Data[annee-2005].gravite_mort++;
        } else if(tmp_gravite == 3){
                year_Data[annee-2005].gravite_grosbobo++;
        } else if(tmp_gravite == 4){
                year_Data[annee-2005].gravite_petitbobo++;
        }
            
        if(year_Data[annee-2005].nb_crash < collision_id){
                year_Data[annee-2005].nb_crash = collision_id;
        }
               
    }

    int ch;
    char c;
    int deroulement = 1;
    
    while(deroulement){
        if(lire_oui_non("Souhaitez vous consulter les statistiques d'une année ? (O/N) : ")){
            annee=lire_entier_borne("\nQuelle année afficher (2005-2024) ? : " ,2005,2024);
            printf("\n--------- Statistiques de l'année %d ------------\n", annee);
            printf("\n  - Nombre de crash : %d", year_Data[annee-2005].nb_crash);
            printf("\n  - Nombre de victimes indemnes : %d", year_Data[annee-2005].gravite_indemne);
            printf("\n  - Nombre de blessés légers : %d", year_Data[annee-2005].gravite_petitbobo);
            printf("\n  - Nombre de blessés graves : %d", year_Data[annee-2005].gravite_grosbobo);
            printf("\n  - Nombre de décès : %d", year_Data[annee-2005].gravite_mort);
            printf("\n\n----------------------------------------------------\n");
        } else {
            printf("\nSortie du programme");
            deroulement = 0;
        }
    }
    

    
    
    
    fclose(f);
    return 0;
}
