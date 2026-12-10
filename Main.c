#include <stdio.h>
#include <stdlib.h>
#define AGE_MAX 120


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

int min1(int a, int b){
    return (a > b) ? b:a;
}


int min2(int a,int b,int c){
    if(a <= b && a <= c){
        return a;
    } else if(b <= a && b <= c){
        return b;
    } else {
        return c;
    }
}

int max1(int a,int b){
    return (a > b) ? a:b;
}

int max2(int a,int b,int c){
    if(a >= b && a >= c){
        return a;
    } else if(b >= a && b >= c){
        return b;
    } else {
        return c;
    }
}

Arbre* RD(Arbre* a){
    Arbre* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - min1(eq_p,0) + 1;
    pivot->eq = max2(eq_a+2,eq_a+eq_p+2,eq_p+1);
    
    return pivot;
}

Arbre* RG(Arbre* a){
    Arbre* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - max1(eq_p,0) -1;
    pivot->eq = min2(eq_a-2,eq_a+eq_p-2,eq_p-1);
    
    return pivot;
}

Arbre* DRD(Arbre* a){
    a->fg = RG(a->fg);
    a = RD(a);

    return a;
}

Arbre* DRG(Arbre* a){
    a->fd = RD(a->fd);
    a = RG(a);

    return a;
}

Arbre* equilibre(Arbre* a){
    if(a->eq == -2){
        if(a->fg->eq == 1 || a->fg->eq == 0){
            a = DRD(a);
        } else if(a->fg->eq == -1){
            a = RD(a);
        }
    }
    if(a->eq == 2){
        if(a->fd->eq == 1 || a->fd->eq == 0  ){
            a = RG(a);
        } else if(a->fd->eq == -1){
            a = DRG(a);
        }
    }
    return a;
}


Arbre* creationAVL(int annee, int id){
    Arbre* a = malloc(sizeof(Arbre));
    if(a == NULL){
        exit(6);
    }

    a->acdt.annee = annee;  
    a->acdt.id_acc = id;
    a->acdt.vehicules = NULL;
    a->fg = NULL;
    a->fd = NULL;
    a->eq = 0;

    return a;

}


Chainon* creationVictime(Victime vic){
    Chainon* n = malloc(sizeof(Chainon));
    if(n == NULL){
        printf("\n\n\n\n\nErreur de malloc\n\n\n\n");
        exit(16);
    }

    n->suivant = NULL;
    n->v.type = vic.type;
    n->v.genre = vic.genre;
    n->v.age = vic.age;
    n->v.gravite = vic.gravite;

    return n;
}

Chainon* insertionVictime(Chainon* LVictime, Victime vic){
    Chainon* n = creationVictime(vic);
    if(LVictime == NULL){
        return n;
    }
    n->suivant = LVictime;
    return n;
}

Lvehicule* creationVehicule(int vehicule_id, int purpose){
    Lvehicule* n = malloc(sizeof(Lvehicule));
        if(n == NULL){
        exit(13);
    }
    n->purpose = purpose;
    n->id_vehi = vehicule_id;
    n->victimes = NULL;
    n->suivant = NULL;
    
    return n;
}

Lvehicule* insertionVehiculeEtVictime(Lvehicule* Vliste,int vehicule_id, int purpose, Victime vic){
    Lvehicule* p = Vliste;
    while(p != NULL && p->id_vehi != vehicule_id){
        p = p->suivant;
    }

    if(p == NULL){
        Lvehicule* n = creationVehicule(vehicule_id, purpose);
        //n->victimes = insertionVictime(n->victimes,vic);
        n->suivant = Vliste;
        return n;
    } else if(p->id_vehi == vehicule_id){
        //p->victimes = insertionVictime(p->victimes,vic);
        return Vliste;
    }

}

Arbre* ajouter(Arbre* a, int vehicule_id, int purpose, Victime vic){
    a->acdt.vehicules = insertionVehiculeEtVictime(a->acdt.vehicules,vehicule_id,purpose,vic);
    return a;
}

Arbre* insertionAVL(Arbre* a, int annee, int crash_id, int vehicule_id, Victime v, int purpose, int* h){
    if(a == NULL){
        *(h) = 1;
        Arbre* n = creationAVL(annee, crash_id);
        //n = ajouter(n, vehicule_id, purpose, v);
        return n;
    }
    if(annee < a->acdt.annee){
        a->fg = insertionAVL(a->fg,annee,crash_id,vehicule_id,v,purpose,h);
        *(h) = -*(h);
    } else if(annee > a->acdt.annee){
       
        a->fd = insertionAVL(a->fd,annee,crash_id,vehicule_id,v,purpose,h);
    } else {
        if(crash_id < a->acdt.id_acc){      
            a->fg = insertionAVL(a->fg,annee,crash_id,vehicule_id,v,purpose,h);
            *(h) = -*(h);
        } else if(crash_id > a->acdt.id_acc){
            a->fd = insertionAVL(a->fd,annee,crash_id,vehicule_id,v,purpose,h);
        } else {
            *(h) = 0;
          //  a = ajouter(a,vehicule_id,purpose,v);
            return a;
        }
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

void afficheInfixe(Arbre * a){
    if(a!=NULL){
        afficheInfixe(a->fg);
        printf(" annnee : %d  id: %d eq : %d \n", a->acdt.annee, a->acdt.id_acc, a->eq);
        afficheInfixe(a->fd);
    }

}

int rechercheNoeud(Arbre *a,int crash_id){

    if(a==NULL){
        return 0;
    }
    while(a->acdt->id_acc!=crash_id){
        if(a->acdt->id_acc>crash_id){
            rechercheNoeud(a->fg,crash_id);
        }
        else{
            rechercheNoeud(a->fd,crash_id);
        }
    }
    return 1;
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
    int test;

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&vehicule_id,&temp,&type,&severite,&genre,&naissance,&purpose)==9){
        if(annee-naissance < AGE_MAX && annee-naissance >= 0){
            
            Vtemp.type = type;
            Vtemp.genre = genre;
            Vtemp.age = annee-naissance;
            Vtemp.gravite = severite;
            data = insertionAVL(data, annee, collision_id, vehicule_id, Vtemp, purpose, &h);
           /* printf(" \n --------------- \n");
            afficheInfixe(data);
            printf(" \n --------------- \n");
            scanf("%d",&test);*/
       }

    }
afficheInfixe(data);
    
    /*int deroulement = 1;
    int dd=0;
    char c;    
    int v = 0;
    char genre1[100];
    char severite1[100];
   

     while(deroulement){
             do{
            printf("Souhaitez vous consulter le récapitulatif d'une crash? (O/N) : ");
            scanf(" %c", &c);
     }while(c != 'O' && c != 'o' && c != 'N' && c != 'n');


     if(c == 'O' || c == 'o'){
        int i=1;
            do{
                printf("En quelle annee c'est passé le crash que vous souhaitez consulter?");
                scanf("%d",&tranche);
            } while(tranche<=2024 || tranche >= 2005);
             do{
                printf("Saisissez l'id du crash que vous souhaitez consulter");
                scanf("%d",&choix_comparaison);
            }while(!rechercheNoeud(a,choix_comparaison));    
            Chainon* temp=//fonction de recherche ;                                                      
            printf("\n\n\n-----------|  Début de l'affichage pour |-----------");
            while(temp!=NULL){
                if(temp->acdt.vehicules.victimes->v->genre==1){
                    genre1=strcpy(genre1,"homme");
                    if(temp->acdt.vehicules.victimes->v->purpose==1){
                        severite1="indemne";          
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==2){
                        severite1=strcpy(genre1,"tue");
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==3){
                        severite1=strcpy(genre1,"blesse grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blesse leger");
                    }
                    }
                else if(temp->acdt.vehicules.victimes->v->age==2){
                        genre1=strcpy(genre1, "femme");
                    if(temp->acdt.vehicules.victimes->v->purpose==1){
                        severite1=strcpy(genre1,"indemne");          
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==2){
                        severite1=strcpy(genre1,"tuee");
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==3){
                        severite1=strcpy(genre1,"blessee grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blessee leger");
                    }
                    }
                else{
                        genre1=strcpy(genre1,"non renseigner");
                         if(a->acdt.vehicules.victimes->v->purpose==1){
                        severite1=strcpy(genre1,"indemne");          
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==2){
                        severite1=strcpy(genre1,"tue");
                    }
                    else if(temp->acdt.vehicules.victimes->v->purpose==3){
                        severite1=strcpy(genre1,"blesse grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blesse leger");
                    }
                    }  
            printf("\n========================================================================");
            printf("\n------------------------------Vehicule n°%d-----------------------------",temp->acdt.vehicules.id_vehi);   
            printf("\n -victime n°%d:\n âge:%d\n genre:%s\n severite:%s\n", i, temp->acdt.vehicules.victimes->v->age , genre1 , severite1);
            printf("\n========================================================================");
            i++;
            temp=temp->suivant;
            }
        }else {
            deroulement=0;
        }
    printf("\n\n-------------|  Fin de l'affichage  |-------------\n\n\n\n", tranche);
    }

        printf("Sortie du programme.\n\n");
        fclose(f);
        free_liste(&pliste);

        return 0;
}


