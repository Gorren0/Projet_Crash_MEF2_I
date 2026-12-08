#include "main.h"

Chainon *creationChainon(int age){
    Chainon *n = malloc(sizeof(Chainon));
        if(n == NULL){
        exit(1);
    }
    n->data.h_pieton = 0;
    n->data.f_pieton = 0;
    n->data.h_passager =0;
    n->data.h_conducteur = 0;
    n->data.f_passager = 0;
    n->data.f_conducteur = 0;
    n->data.nd = 0;

    n->suivant=NULL;
    n->age= age;
    
    return n;
}

Chainon* insertionCroissante(Chainon** pliste, int age){
    if(*pliste == NULL){
        *pliste = creationChainon(age);
        return *pliste;
    }
    if((*pliste)->age > age){
        Chainon* n = creationChainon(age);
        n->suivant = *pliste;
        *pliste = n;
        return *pliste;
    } else if((*pliste)->age == age){
        return *pliste;
    }

    Chainon* p = *pliste;
    while(p->suivant != NULL && p->suivant->age <= age){
        p = p->suivant;
    }
    if(p->age == age){
        return p;
    }

    Chainon* n = creationChainon(age);
    n->suivant = p->suivant;
    p->suivant = n;

    return n;

}


int age_maximum(Chainon *pliste){
    if(pliste==NULL){
        return 0;
    }
    Chainon *p=pliste;
    while(p->suivant != NULL){
        p = p->suivant;
    }

    return p->age;
}

float calcul_total_femme(Chainon* pliste, int min, int max){
    float f = 0;
    Chainon* p = pliste;
    while(p != NULL && p->age < min){
        p = p->suivant;
    }
    while(p != NULL && p->age <= max){
        f += p->data.f_pieton + p->data.f_conducteur + p->data.f_passager;
        p = p->suivant;
        
    }
    return f;
}

int nombre_total_victimes(Chainon* pliste, int filtre_genre, int filtre_type, int min, int max){
    int total = 0;
    Chainon* p = pliste;
    while(p!=NULL && p->age < min){
        p = p->suivant;
    }

    while(p != NULL && p->age <= max){
        if (filtre_genre == 1 || filtre_genre == 3) {
            if (filtre_type == 1 || filtre_type == 4)
                total += p->data.f_conducteur;
            if (filtre_type == 2 || filtre_type == 4)
                total += p->data.f_passager;
            if (filtre_type == 3 || filtre_type == 4)
                total += p->data.f_pieton;
        }

        if (filtre_genre == 2 || filtre_genre == 3) {
            if (filtre_type == 1 || filtre_type == 4)
                total += p->data.h_conducteur;
            if (filtre_type == 2 || filtre_type == 4)
                total += p->data.h_passager;
            if (filtre_type == 3 || filtre_type == 4)
                total += p->data.h_pieton;
        }
    
    p = p->suivant;
    }
    

    return total;
}

void AffichageStats(Chainon* pliste, int comparaison, int filtre_genre, int filtre_type, int min, int max){
    if(pliste == NULL){
        printf("\n\nLe fichier est vide\n");
        exit(3);
    }
    
    Chainon* p = pliste;
    while(p!=NULL && p->age < min){
        p = p->suivant;
    }

    printf("\n========================================================================");
    printf("\n------------------------|  Entre %d et %d ans  |------------------------\n", min, max);
    if(p == NULL || p->age > max){
        printf("\n         Aucune donnée n'est disponible pour cette tranche d'âge\n\n");
        return;
    }
    
    if(comparaison == 1  && filtre_genre == 3){
        float homme_totale_tranche = (float)nombre_total_victimes(pliste,2,filtre_type,min,max);
        float femme_totale_tranche = (float)nombre_total_victimes(pliste,1,filtre_type,min,max);
        float totale_tranche  = homme_totale_tranche + femme_totale_tranche;
        if(totale_tranche > 0){
            float prct_homme = (homme_totale_tranche/totale_tranche)*100.0;
            float prct_femme = (femme_totale_tranche/totale_tranche)*100.0;
            printf(" -  Pourcentage femme : %.2f%%\n", prct_femme);
            printf(" -  Pourcentage homme : %.2f%%\n", prct_homme);
        } else {
            printf("\n Aucune donnée n'est disponible pour cette tranche d'âge avec ce filtre\n\n");
        }
        




    } else if(comparaison == 2 && filtre_type == 4){
        float total_conducteurs = (float)nombre_total_victimes(pliste,filtre_genre,1,min,max);
        float total_passagers  = (float)nombre_total_victimes(pliste,filtre_genre,2,min,max);
        float total_piétons = (float)nombre_total_victimes(pliste,filtre_genre,3,min,max);
        float total_victimes = total_conducteurs+total_passagers+total_piétons;

        if(total_victimes > 0){
                float prct_conducteurs = (total_conducteurs/total_victimes)*100.0;
            float prct_passagers = (total_passagers/total_victimes)*100.0;
            float prct_piétons = (total_piétons/total_victimes)*100.0;

            printf(" -  Pourcentage conducteurs : %.2f%%\n", prct_conducteurs);
            printf(" -  Pourcentage passagers : %.2f%%\n", prct_passagers);
            printf(" -  Pourcentage piétons : %.2f%%\n", prct_piétons);
        } else {
            printf("\n Aucune donnée n'est disponible pour cette tranche d'âge avec ce filtre\n\n");
        }
        


    } else {
        float total_global = (float)nombre_total_victimes(pliste,filtre_genre,filtre_type,0,AGE_MAX);
        float total_filtre = (float)nombre_total_victimes(pliste,filtre_genre,filtre_type,min,max);

        if(total_global > 0){
            float prct_filtre = (total_filtre/total_global)*100.0;
            printf(" -  Pourcentage de la tranche d'âge sur l'ensemble des âge: %.2f%%\n", prct_filtre);
        } else {
            printf("\n Aucune donnée n'est disponible pour cette tranche d'âge avec ce filtre\n");
        }
        
    }

    printf("\n========================================================================\n");
    return;
}



void free_liste(Chainon** pliste){
    Chainon* p = *(pliste);

    while(p!=NULL){
        Chainon* temp = p;
        p = p->suivant;
        free(temp);
    }
    

}



int run_age_data(char * nom_fichier){
    FILE*f = fopen(nom_fichier,"r");
    if(f == NULL){
        exit(1);
    }
    char tmp[1000];
    int type;
    int genre;
    int naissance;
    int temp;
    int annee;
    Chainon* pliste = NULL;
  
    

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&temp,&temp,&temp,&type,&temp,&genre,&naissance,&temp)==9){
       if(annee-naissance <= AGE_MAX && annee-naissance >= 0){
            Chainon* n = insertionCroissante(&pliste,annee-naissance);
            if(genre==1){
                if(type==1){
                n->data.h_conducteur++;
            } else if(type==2){
                n->data.h_passager++;
            } else if(type==3){
                n->data.h_pieton++;
            } 
            
            } else if(genre==2){
                if(type==1){
                    n->data.f_conducteur++;
                }
                else if(type==2){
                    n->data.f_passager++;
                }
                else if(type==3){
                    n->data.f_pieton++;
                }
                
                
            } else {
                n->data.nd++;
            }
        }
       
    }
    if(pliste == NULL){
        printf("Le fichier est vide");
        exit(2);
    }

    int age_maxi = age_maximum(pliste); 
    int deroulement = 1;
    int dd=0;
    char c;
    int i;
    int v = 0;

    while(deroulement){
        int choix_comparaison = 0;
        int choixf_genre = 0;
        int choixf_type = 0;
        int choix03 = 0;
        int tranche = 0;

        if(dd == 1){
            do{
            printf("Souhaitez vous consulter les statistiques d'une autre tranche âge ? (O/N) : ");
            scanf(" %c", &c);
            } while(c != 'O' && c != 'o' && c != 'N' && c != 'n');
        } else {
            do{
                if(v){
                    printf("\033[31mOUI ou NON ? (O/N) : \033[0m");
                        scanf(" %c", &c);

                } 
                else {
                    printf("Souhaitez vous consulter les statistiques d'une tranche âge ? \033[31m(O/N) \033[0m: ");
                scanf(" %c", &c);
                }
                v = 1;
            } while(c != 'O' && c != 'o' && c != 'N' && c != 'n');
        }
        

        if(c == 'O' || c == 'o'){
            do{
                printf("De combien sont les tranches d'âge que vous souhaitez étudier \033[31m(max: %d) \033[0m: ", age_maxi);
                scanf("%d",&tranche);
            } while(tranche<=0 || tranche > age_maxi);

            do{
                printf("\nSouhaitez vous voir les statistiques :\n             1 - De genre\n             2 - De type de victimes\n\nChoix : ");
                scanf("%d",&choix_comparaison);
            }while(choix_comparaison!=1 && choix_comparaison!=2);

            do{
                printf("\nQuel genre afficher :\n             1 - Femmes uniquement\n             2 - Hommes uniquement\n             3 - Les deux\n\nChoix : ");
                scanf("%d",&choixf_genre);
            }while(choixf_genre!=1 && choixf_genre!=2 && choixf_genre!=3);

            do{
                printf("\nQuel type d'usager choisir :\n             1 - Conducteurs\n             2 - Passager:\n             3 - Pieton\n             4 - Tous\n\nChoix : ");
                scanf("%d",&choixf_type);
            }while(choixf_type!=1 && choixf_type!=2 && choixf_type!=3 &&choixf_type!=4);            

            printf("\n\n\n-----------|  Début de l'affichage pour tranche de %d ans  |-----------", tranche);

            for(i=0; i<=age_maxi; i=i+tranche){
                int fin=i+tranche-1;
                if(fin>age_maxi){
                    fin= age_maxi;
                }
                AffichageStats(pliste,choix_comparaison,choixf_genre,choixf_type,i,fin);
            }

        } else {
            printf("Sortie du programme.\n\n");
            fclose(f);
            free_liste(&pliste);

            return 0;
        }
    printf("\n\n-------------|  Fin de l'affichage pour tranche de %d ans  |-------------\n\n\n\n", tranche);
    dd = 1;
    }

        printf("Sortie du programme.\n\n");
        fclose(f);
        free_liste(&pliste);

        return 0;
}
