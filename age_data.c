#include "main.h"

Chainonage *creationChainon(int age){//creation d'un chainon contenant un age 
    Chainonage *n = malloc(sizeof(Chainonage));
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

Chainonage* insertionCroissante(Chainonage** pliste, int age){//insert dans une liste chainée de manière croissant, la fonction return l'adresse du chainon créé ou de celui qui existe déjà pour l'utiliser dans le programme principal
    if(*pliste == NULL){//cas où la liste est vide
        *pliste = creationChainon(age);
        return *pliste;
    }
    if((*pliste)->age > age){//on rajoute au début et la position du premier chainon devient ce chainon
        Chainonage* n = creationChainon(age);
        n->suivant = *pliste;
        *pliste = n;
        return *pliste;
    } else if((*pliste)->age == age){
        return *pliste;//le premier chainon est celui qu'on recherche
    }

    Chainonage* p = *pliste;
    while(p->suivant != NULL && p->suivant->age <= age){
        p = p->suivant;
    }
    if(p->age == age){//le chainon existe déjà, on retourne son addresse
        return p;
    }

    Chainonage* n = creationChainon(age);//on rajoute le chainon au milieu de la liste où à la fin
    n->suivant = p->suivant;
    p->suivant = n;

    return n;

}


int age_maximum(Chainonage *pliste){//age maximum dans la liste chainée. Soit le dernier chainon
    if(pliste==NULL){
        return 0;
    }
    Chainonage *p=pliste;
    while(p->suivant != NULL){
        p = p->suivant;
    }

    return p->age;
}

float calcul_total_femme(Chainonage* pliste, int min, int max){//calcul le nombre de femmes entre une tranche d'âge min et max
    float f = 0;
    Chainonage* p = pliste;
    while(p != NULL && p->age < min){
        p = p->suivant;
    }
    while(p != NULL && p->age <= max){
        f += p->data.f_pieton + p->data.f_conducteur + p->data.f_passager;
        p = p->suivant;
        
    }
    return f;
}

int nombre_total_victimes(Chainonage* pliste, int filtre_genre, int filtre_type, int min, int max){//retourne le nombre de victimes sur un tranche en fonction des filtres
    int total = 0;
    Chainonage* p = pliste;
    while(p!=NULL && p->age < min){//on va jusqu'au début de la tranche
        p = p->suivant;
    }

    while(p != NULL && p->age <= max){//tant que le chainon a un âge dans la tranche min et max, on avance dans la liste
        if (filtre_genre == 1 || filtre_genre == 3){ //on prend en compte les que femmes si on choisit 1 ou 3 dans le filtre de genre
            if(filtre_type == 1 || filtre_type == 4){
                total += p->data.f_conducteur;
            }
            if(filtre_type == 2 || filtre_type == 4){
                total += p->data.f_passager;
            }   
            if(filtre_type == 3 || filtre_type == 4){
                total += p->data.f_pieton;
            }
                
        }

        if (filtre_genre == 2 || filtre_genre == 3){
            if(filtre_type == 1 || filtre_type == 4){
                total += p->data.h_conducteur;
            }
                
            if(filtre_type == 2 || filtre_type == 4){
                total += p->data.h_passager;
            }
                
            if(filtre_type == 3 || filtre_type == 4){
                total += p->data.h_pieton;
            }    
        }
    
    p = p->suivant;
    }
    

    return total;
}

void AffichageStats(Chainonage* pliste, int comparaison, int filtre_genre, int filtre_type, int min, int max){
    if(pliste == NULL){
        printf("\n\nLe fichier est vide\n");
        exit(3);
    }
    
    Chainonage* p = pliste;
    while(p!=NULL && p->age < min){//on va jusqu'au début de la tranche
        p = p->suivant;
    }

    printf("\n========================================================================");
    if(min != max){
        printf("\n------------------------|  Entre %d et %d ans  |------------------------\n", min, max);
    } else {
        printf("\n------------------------|  Victimes de %d ans  |------------------------\n", min);
    }
    
    if(p == NULL || p->age > max){
        printf("\n         Aucune donnée n'est disponible pour cette tranche d'âge\n\n");
        return;
    }
    
    if(comparaison == 1  && filtre_genre == 3){//si on choisit de comparer par genre et qu'on choisit les femmes et les hommes, alors on comparera la proportion de femmes et d'hommes  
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
        




    } else if(comparaison == 2 && filtre_type == 4){//si on choisit de comparer par type d'usager et qu'on choisit d'afficher tous les types, alors on affiche la proportion pour chaque type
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
        


    } else {//sinon on affiche simplement la proportion de chaque tranche sur l'ensemble des victimes tout âge confondus (en prenant en compte les filtre)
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



void libere_liste(Chainonage** pliste){//vide les mémoires allouées
    Chainonage* p = *(pliste);

    while(p!=NULL){
        Chainonage* temp = p;
        p = p->suivant;
        free(temp);
    }
    

}



int run_age_data(char * nom_fichier){//focntion principale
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
    Chainonage* pliste = NULL;
  
    

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&temp,&temp,&temp,&type,&temp,&genre,&naissance,&temp)==9){
       if(annee-naissance <= AGE_MAX && annee-naissance >= 0){
            Chainonage* n = insertionCroissante(&pliste,annee-naissance);//on récupère l'adresse du noeud dans lequel on va mettre les infos dans n. On fait passer &pliste pour ne pas perde le début de la liste si on rajoute un noeud au début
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
    char c;
    int i;
    int v = 0;

    while(deroulement){
        int choix_comparaison = 0;
        int choixf_genre = 0;
        int choixf_type = 0;
        int choix03 = 0;
        int tranche = 0;

        if(lire_oui_non("Souhaitez vous consulter les statistiques d'une tranche âge ? (O/N) :")){
            tranche=lire_entier_borne("De combien sont les tranches d'âge que vous souhaitez étudier", 1, age_maxi);
            choix_comparaison=lire_entier_borne("\nSouhaitez vous voir les statistiques :\n             1 - De genre\n             2 - De type de victimes\n\nChoix", 1,2);
            choixf_genre=lire_entier_borne("\nQuel genre afficher :\n             1 - Femmes uniquement\n             2 - Hommes uniquement\n             3 - Les deux\n\nChoix", 1,3);
            choixf_type=lire_entier_borne("\nQuel type d'usager choisir :\n             1 - Conducteurs\n             2 - Passager:\n             3 - Pieton\n             4 - Tous\n\nChoix",1,4);

            printf("\n\n\n-----------|  Début de l'affichage pour tranche de %d ans  |-----------", tranche);

            for(i=0; i<=age_maxi; i=i+tranche){//boucle qui donne où commencent et finissent les différente tranches d'ages en fonction de la tranche choisie par l'utilisateur  
                int fin=i+tranche-1;
                if(fin>age_maxi){
                    fin= age_maxi;
                }
                AffichageStats(pliste,choix_comparaison,choixf_genre,choixf_type,i,fin);//affiche les stats dans le tranche d'âge allant de i à fin
            }
            printf("\n\n-------------|  Fin de l'affichage pour tranche de %d ans  |-------------\n\n\n\n", tranche);

        } else {
            deroulement = 0;
        }
    }

        printf("Sortie du programme.\n\n");
        fclose(f);
        libere_liste(&pliste);

        return 0;
}
