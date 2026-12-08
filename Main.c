#include <stdio.h>
#include <stdlib.h>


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

Arbre* creationAVL(int annee, int id){
    Arbre* a = malloc(sizeof(Arbre));
    if(a == NULL){
        exit(6);
    }
    a->acdt.annee = annee;  
    a->acdt.id = id;
    a->fg = NULL;
    a->fd = NULL;
    a->eq = 0;

    return a;

}

Lvehicule* creationListeVehicules(int vehicule_id, int purpose){
    Chainon *n = malloc(sizeof(Lvehicule));
        if(n == NULL){
        exit(13);
    }
    n->purpose = purpose;
    n->victimes = NULL;
    n->suivant = NULL;
    
    return n;
}

Lvehicule* insertionVehicule(Lvehicule* Vliste,int vehicule_id, int purpose, Victime vic){
    //Lvehicule* n = creationListeVehicules(vehicule_id, purpose);
    if(Vliste == NULL){
        return n;
    }
    Lvehicule* p = Vliste;
    while(p != NULL && p->id_vehi != vehicule_id){
        p = p->suivant;
    }

    if(p->id_vehi == vehicule_id){
        p->victimes = ajouterVictime(p->victimes,vic);
        // return peut etre
    } else {
        n->suivant = Vliste;
        n->victimes = ajouterVictime(n->victimes,vic);
        
    }


}

Avl* ajouterVehicule(Arbre* a, int vehicule_id, int purpose){
    
    a->acdt.vehicules


    return a;
}

Avl* insertionAVL(Arbre* a, int annee, int id, int vehicule_id, Victime c, int purpose, int* h){
    if(a == NULL){
        *(h) = 1;
        Arbre* n = creationAVL(annee,id);
        n = //on rajoute tt le caca des véhicules et victimes;
        return n;
    }
    if(annee < a->acdt.annee){
        a->fg = insertionAVL(a->fg,e,h);
        *(h) = -*(h);
    } else if(e > a->data){
        a->fd = insertionAVL(a->fd,e,h);
    } else {
        *(h) = 0;
        return a;
    }

    if(*(h) != 0){
        a->eq = a->eq + *(h);
        a = equilibre(a);
        if(a->eq == 0){
            *(h) = 0;
        } else {
            *(h) = 1;
        }
    }

    return a;
}

int main(){
    FILE*f = fopen("cy_crash_tech_small_shuffled.csv","r");
    if(f == NULL){
        printf("erreur1");
        exit(1);
    }
    char tmp[1000];
    int type;
    int severite;
    int purpose;
    int collision_id;
    int vehicule_id;
    int genre;
    int naissance;
    int temp;
    int annee;
    int annee1;
    int id_max;
    int h;
    Arbre* data = NULL;
    Victime Vtemp = {0};

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&vehicule_id,&temp,&type,&severite,&genre,&naissance,&purpose)==9){
        if(annee-naissance < AGE_MAX && annee-naissance >= 0){
            Vtemp.type = type;
            Vtemp.genre = genre;
            Vtemp.age = annee-naissance;
            Vtemp.gravite = severite;
            Arbre* data = insertionAVL(data, collision_id, vehicule_id, Vtemp, purpose, &h);
       }
    }

    return  0;
}
