#include "main.h"

int run_year_data(char * nom_fichier){
    printf(" nom : %s \n",nom_fichier);
    Annee a;
    a.nb_crash=0;
    a.severity_safe=0;
    a.severity_dead=0;
    a.severity_hurtbig=0;
    a.severity_hurtlittle=0;
    Annee year_Data[20];
    for(int i=0; i<20 ;i++){
        year_Data[i]=a;}
    int annee, collision_id, tmp, tmp_severity;
    char temps[1000];
    FILE*f = fopen(nom_fichier,"r");
    if(f == NULL){
        printf("erreur");
        exit(5);
    }
    
    fgets(temps,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&tmp,&tmp,&tmp,&tmp_severity,&tmp,&tmp,&tmp)==9){
        if(tmp_severity == 1){
                year_Data[annee-2005].severity_safe++;
        } else if(tmp_severity == 2){
                year_Data[annee-2005].severity_dead++;
        } else if(tmp_severity == 3){
                year_Data[annee-2005].severity_hurtbig++;
        } else if(tmp_severity == 4){
                year_Data[annee-2005].severity_hurtlittle++;
        }
            
        if(year_Data[annee-2005].nb_crash < collision_id){
                year_Data[annee-2005].nb_crash = collision_id;
        }
               
    }

    
    char c;
    int deroulement = 1;
    
    while(deroulement){
        do{
            printf("Souhaitez vous consulter les statistiques d'une année ? (Y/N) : ");
            scanf(" %c", &c);
        } while(c != 'Y' && c != 'y' && c != 'N' && c != 'n');
        
        if(c == 'Y' || c == 'y'){
            do{
                printf("\nQuelle année afficher (2005-2024) ? : ");
                scanf("%d", &annee);
            } while(annee < 2005 || annee > 2024);
            printf("\n--------- Statistiques de l'année %d ------------\n", annee);
            printf("\n  - Nombre de crash : %d", year_Data[annee-2005].nb_crash);
            printf("\n  - Nombre de victimes indemnes : %d", year_Data[annee-2005].severity_safe);
            printf("\n  - Nombre de blessés légers : %d", year_Data[annee-2005].severity_hurtlittle);
            printf("\n  - Nombre de blessés graves : %d", year_Data[annee-2005].severity_hurtbig);
            printf("\n  - Nombre de décès : %d", year_Data[annee-2005].severity_dead);
            printf("\n\n----------------------------------------------------\n");
        } else {
            printf("\nSortie du programme");
            deroulement = 0;
        }
    }
    

    
    
    
    fclose(f);
    return 0;
}
