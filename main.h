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
    Chainon* victimes;
    struct lvehicule* suivant;
} Lvehicule;

typedef struct{
    int annee;
    int id;
    Lvehicule* vehicules;
} Accident;

typedef struct arbre{
    Accident acdt;
    struct arbre* fg;
    struct arbre* fd;
    int eq;
} Arbre;


/*Avl *rotationDroite(Avl *a){
    Avl *pivot=a->fg;
    a->fg=pivot->fd;
    pivot->fd=a;
    return pivot;
}

Avl *rotationGauche(Avl *a){
    Avl *pivot=a->fd;
    a->fd=pivot->fg;
    pivot->fg=a;
    return pivot;
}

Avl *doubleRotationDroite(Avl *a){
    a->fg=rotationGauche(a->fg);
    a=rotationDroite(a);
    return a;
}

Avl *doubleRotationGauche(Avl *a){
    a->fd=rotationDroite(a->fd);
    a=rotationGauche(a);
    return a;
}

int rechercherAVL(Avl* a, int e){
    if(a == NULL){ 
        return 0;    
    }
    if(e < a->acdt.id){
        return rechercherAVL(a->fg;e);
    } else if(e > a->acdt.id){
        return rechercherAVL(a->fd;e);
    }

    return 1;
}

Avl *equilibrage(Avl *a){
    if(a->eq==-2){
            //rotation droite
        if(a->fg->eq==1){
            doubleRotationDroite(a);
        }
        else{
            rotationDroite(a);
        }
        }
    
    if(a->eq==2){
     a=a->fd->eq == -1 ? doubleRotationGauche(a) : rotationGauche(a);       //rotation gauche
    }
    return a;
}








*/
