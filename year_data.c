#include "main.h"

void meilleur_annee_mort(Annee year_Data[ANNEE_MAX]){//fonctions qui affiche la meilleur oou pire année en parcourant le tableau
    int min_mort=year_Data[0].gravite_mort;
    int meilleur_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(min_mort>year_Data[i].gravite_mort){
            min_mort=year_Data[i].gravite_mort;
            meilleur_annee=i;
        }
    }
    meilleur_annee=meilleur_annee+2005;
    printf("\nMeilleur annee en terme de mort : %d avec %d\n", meilleur_annee,min_mort); 
}

void pire_annee_mort(Annee year_Data[ANNEE_MAX]){
    int max_mort=0;
    int pire_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(max_mort<year_Data[i].gravite_mort){
            max_mort=year_Data[i].gravite_mort;
            pire_annee=i;
        }
    }
    pire_annee=pire_annee+2005;
    printf("Pire annee en terme de mort : %d avec %d\n\n", pire_annee,max_mort); 
}

void meilleur_annee_accident(Annee year_Data[ANNEE_MAX]){
    int min_acc=year_Data[0].nb_crash;
    int meilleur_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(min_acc>year_Data[i].nb_crash){
            min_acc=year_Data[i].nb_crash;
            meilleur_annee=i;
        }
    }
    meilleur_annee=meilleur_annee+2005;
    printf("\nMeilleur annee en terme d'accident : %d avec %d\n", meilleur_annee,min_acc); 
}

void pire_annee_accident(Annee year_Data[ANNEE_MAX]){
    int max_acc=0;
    int pire_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(max_acc<year_Data[i].nb_crash){
            max_acc=year_Data[i].nb_crash;
            pire_annee=i;
        }
    }
    pire_annee=pire_annee+2005;
    printf("Pire annee en terme d'accident : %d avec %d\n\n", pire_annee,max_acc); 
}

void meilleur_annee_petitbobo(Annee year_Data[ANNEE_MAX]){
    int min_petitbobo=year_Data[0].gravite_petitbobo;
    int meilleur_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(min_petitbobo>year_Data[i].gravite_petitbobo){
            min_petitbobo=year_Data[i].gravite_petitbobo;
            meilleur_annee=i;
        }
    }
    meilleur_annee=meilleur_annee+2005;
    printf("\nMeilleur annee en terme de blessés légers : %d avec %d\n", meilleur_annee,min_petitbobo); 
}

void pire_annee_petitbobo(Annee year_Data[ANNEE_MAX]){
    int max_petitbobo=0;
    int pire_annee=0;
    for(int i=0;i<20;i++){
        if(max_petitbobo<year_Data[i].gravite_petitbobo){
            max_petitbobo=year_Data[i].gravite_petitbobo;
            pire_annee=i;
        }
    }
    pire_annee=pire_annee+2005;
    printf("Pire annee en terme de blessés légers : %d avec %d\n\n", pire_annee,max_petitbobo); 
}

void meilleur_annee_grosbobo(Annee year_Data[ANNEE_MAX]){
    int min_grosbobo=year_Data[0].gravite_grosbobo;
    int meilleur_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(min_grosbobo>year_Data[i].gravite_grosbobo){
            min_grosbobo=year_Data[i].gravite_grosbobo;
            meilleur_annee=i;
        }
    }
    meilleur_annee=meilleur_annee+2005;
    printf("\nMeilleur annee en terme de blessés graves : %d avec %d\n", meilleur_annee,min_grosbobo); 
}

void pire_annee_grosbobo(Annee year_Data[ANNEE_MAX]){
    int max_grosbobo=0;
    int pire_annee=0;
    for(int i=0;i<20;i++){
        if(max_grosbobo<year_Data[i].gravite_grosbobo){
            max_grosbobo=year_Data[i].gravite_grosbobo;
            pire_annee=i;
        }
    }
    pire_annee=pire_annee+2005;
    printf("Pire annee en terme de blessés graves : %d avec %d\n\n", pire_annee,max_grosbobo); 
}

void meilleur_annee_indemne(Annee year_Data[ANNEE_MAX]){
    int min_indemne=year_Data[0].gravite_indemne;
    int meilleur_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(min_indemne>year_Data[i].gravite_indemne){
            min_indemne=year_Data[i].gravite_indemne;
            meilleur_annee=i;
        }
    }
    meilleur_annee=meilleur_annee+2005;
    printf("\nPire annee en terme de personnne indemne : %d avec %d\n", meilleur_annee,min_indemne); 
}

void pire_annee_indemne(Annee year_Data[ANNEE_MAX]){
    int max_indemne=0;
    int pire_annee=0;
    for(int i=0;i<ANNEE_MAX;i++){
        if(max_indemne<year_Data[i].gravite_indemne){
            max_indemne=year_Data[i].gravite_indemne;
            pire_annee=i;
        }
    }
    pire_annee=pire_annee+2005;
    printf("Meilleur annee en terme de personne indemne : %d avec %d\n\n", pire_annee,max_indemne); 
}

int run_year_data(char * nom_fichier){
    Annee a;
    a.nb_crash=0;
    a.gravite_indemne=0;
    a.gravite_mort=0;
    a.gravite_grosbobo=0;
    a.gravite_petitbobo=0;
    Annee year_Data[ANNEE_MAX];
    for(int i=0; i<ANNEE_MAX ;i++){//intialise toutes les cases avec des champs = 0;
        year_Data[i]=a;
    }
    
    int annee, collision_id, tmp, tmp_gravite;
    char temps[1000];
    FILE*f = fopen(nom_fichier,"r");
    if(f == NULL){
        printf("erreur\n");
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
            
        if(year_Data[annee-2005].nb_crash < collision_id){//pour avoir le nombre de crash on cherche le collision_id le plus grand dans l'année en question
                year_Data[annee-2005].nb_crash = collision_id;
        }
               
    }

    int choix;
    int choix_cate;
    int deroulement = 1;
    
    while(deroulement){//affichage 
        choix=lire_entier_borne("\n\nSouhaitez vous : \n  1 - Consulter les statistiques d'une année  \n  2 - Consulter les pires et meilleurs années du document\n  3 - Sortir du programme\n\n Choix" ,1,3);
        if(choix==1){
            annee=lire_entier_borne("\nQuelle année afficher (2005-2024)" ,2005,2024);
            printf("\n--------- Statistiques de l'année %d ------------\n", annee);
            printf("\n  - Nombre de crash : %d", year_Data[annee-2005].nb_crash);
            printf("\n  - Nombre de victimes indemnes : %d", year_Data[annee-2005].gravite_indemne);
            printf("\n  - Nombre de blessés légers : %d", year_Data[annee-2005].gravite_petitbobo);
            printf("\n  - Nombre de blessés graves : %d", year_Data[annee-2005].gravite_grosbobo);
            printf("\n  - Nombre de décès : %d", year_Data[annee-2005].gravite_mort);
            printf("\n\n----------------------------------------------------\n");
        } 
        else if(choix==2){
            choix_cate=lire_entier_borne("\nMeilleur/Pire statistiques pour : \n  1 - Nombre de morts \n  2 - Nombre de blessés graves  \n  3 - Nombre de blessés légers  \n  4 - Nombre de personnes indemne  \n  5 - Nombre d'accidents  \n\nChoix" ,1,5);
            if(choix_cate==1){
                meilleur_annee_mort(year_Data);
                pire_annee_mort(year_Data);
            }
            if(choix_cate==2){
                meilleur_annee_grosbobo(year_Data);
                pire_annee_grosbobo(year_Data);
            }
            if(choix_cate==3){
                meilleur_annee_petitbobo(year_Data);
                pire_annee_petitbobo(year_Data);
            }
            if(choix_cate==4){
                meilleur_annee_indemne(year_Data);
                pire_annee_indemne(year_Data);
            }
            if(choix_cate==5){
                meilleur_annee_accident(year_Data);
                pire_annee_accident(year_Data);
            }
        }
        else if(choix==3){
            deroulement = 0;
        } 
    }

    printf("\nSortie du programme\n");
    fclose(f);
    return 0;
}
