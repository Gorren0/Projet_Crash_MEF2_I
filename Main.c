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
 int deroulement = 1;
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
            }while(/*mettre une condition pour que ce soit un id valide*/);    
            Chainon* temp=//fonction de recherche ;                                                      
            printf("\n\n\n-----------|  Début de l'affichage pour |-----------");
            while(temp!=NULL){
                if(a->acdt.vehicules.victimes->v->age==1){
                    genre1=strcpy(genre1,"homme");
                    if(a->acdt.vehicules.victimes->v->age==1){
                        severite1="indemne";          
                    }
                    else if(a->acdt.vehicules.victimes->v->age==2){
                        severite1=strcpy(genre1,"tue");
                    }
                    else if(a->acdt.vehicules.victimes->v->age==3){
                        severite1=strcpy(genre1,"blesse grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blesse leger");
                    }
                    }
                else if(a->acdt.vehicules.victimes->v->age==2){
                        genre1=strcpy(genre1, "femme");
                    if(a->acdt.vehicules.victimes->v->age==1){
                        severite1=strcpy(genre1,"indemne");          
                    }
                    else if(a->acdt.vehicules.victimes->v->age==2){
                        severite1=strcpy(genre1,"tuee");
                    }
                    else if(a->acdt.vehicules.victimes->v->age==3){
                        severite1=strcpy(genre1,"blessee grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blessee leger");
                    }
                    }
                else{
                        genre1=strcpy(genre1,"non renseigner");
                         if(a->acdt.vehicules.victimes->v->age==1){
                        severite1=strcpy(genre1,"indemne");          
                    }
                    else if(a->acdt.vehicules.victimes->v->age==2){
                        severite1=strcpy(genre1,"tue");
                    }
                    else if(a->acdt.vehicules.victimes->v->age==3){
                        severite1=strcpy(genre1,"blesse grave");
                    }
                    else{
                        severite1=strcpy(genre1,"blesse leger");
                    }
                    }   
            printf("\n victime n°%d:\n âge:%d\n genre:%s\n severite:%s\n", i, Victime.age , genre1 , severite1);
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

