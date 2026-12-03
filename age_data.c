
#include<stdlib.h>
#include<stdio.h>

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
int age_max=0;
Chainon *p=pliste;
while(pliste!=NULL){
if(p->age > p->suivant->age){
    age_max=p->age;
    p=p->suivant;
}
}
return age_max;
}

void afficherChainon(Chainon* pliste){
    Chainon* p = pliste;
    while(p!=NULL){
        printf("Age : %d  ----- %d\n", p->age,p->data.h_conducteur);
        p = p->suivant;
    }
    return;
}


int main(){
    FILE*f = fopen("cy_crash_tech_small_shuffled(2).csv","r");
    if(f == NULL){
        printf("erreur1");
        exit(1);
    }
    char tmp[1000];
    int type;
    int genre;
    int naissance;
    int temp;
    int annee;
    Chainon* pliste=NULL;
  
    

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&temp,&temp,&temp,&type,&temp,&genre,&naissance,&temp)==9){
       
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

    return 0;

int age_maxi=age_maximum(pliste);
int deroulement=1;
int choix0=0;
int choix1=0;
int choix2=0;
int c;
int tranche=0;

 while(deroulement){
    do{
            printf("Souhaitez vous consulter les statistiques d'un âge ? (Y/N) : ");
            scanf(" %c", &c);
        } while(c != 'Y' && c != 'y' && c != 'N' && c != 'n');
        if(c == 'Y' || c == 'y'){
            do{
            printf("De cmb sont les tranches d'âge qu vous souhaitez étuidier\n");
            scanf("%d",&tranche);
        }while(tranche>0 && tranche<age_maxi);
        for(int i=0; i<=age_maxi; i=i+tranche){
            int fin=i+tranche-1;
            if(fin>age_maxi){
                fin= age_maxi;
            }
            printf("--------------------------------------------------------------------------------------------------\n");
            printf("entre %d et %d ans:",i,fin);
        }
        }
        do{
            printf("souhaitez vous voir les statistiques :1-de genre:\n2-de type de victimes:\n3-Les deux:\n");
            scanf("%d",&choix0);
        }while(choix0!=1 && choix0!=2 && choix0!=3);
        

        

    }
    {
            printf("\nSortie du programme");
            deroulement = 0;
        }
        return 0;
}

