#include "age_data.h"

Chainon *creationChainon(int age){
Chainon *n=malloc(sizeof(Chainon));
if(n==NULL){
    exit(1);
}
n->data={0};
n->suivant=NULL;
n->age=0;
return n;
}
Chainon* insertionCroissante(Chainon* pliste, int age){
    Chainon* n = creationChainon(age);
    if(pliste == NULL){
        return n;
    }

    if(pliste->age > age){
        n->suivant = pliste;
        return n;
    }
    if(pliste->age == age){
        return pliste;
    }

    Chainon* p = pliste;
    while(p->suivant != NULL && p->suivant->age < age){
        if(p->suivant->age == age){
            return pliste;
        }
        pliste = p->suivant;
    }
    n->suivant = pliste->suivant;
    p->suivant = n;

    return pliste;
}



int main(){
FILE*f = fopen("cy_crash_tech_big_shuffled.csv","r");
if(f == NULL){
    printf("erreur");
    exit(1);
}
char tmp[1000];
int type;
int genre;
int naissance;
int temp;
int annee;
Chainon* pliste=NULL;

  fgets(temps,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&tmp,&tmp,&tmp,&type,&tmp,&genre,&naissance,&tmp)==9){
       
       pliste=insertionCroissante(pliste,annee-naissance)  
        if(genre==1){
            n->h++;
        }
        else if(genre==2){
            n->f++;
        }
        else{
            n->nb++;
        }
        if(type==1){
            n->conducteur++
        }
        else if(type==2){
            n->passager++
        }
        else if(type==3){
            n->pieton++
        }
        else if(1>type || 3<type){
        printf("ton document est érroné.");
        }
    }
