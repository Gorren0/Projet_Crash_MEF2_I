#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

Lvehicule* insertionVehiculeEtVictime(Lvehicule* Vliste, int vehicule_id, int purpose, Victime vic)
{
    if(Vliste == NULL || vehicule_id < Vliste->id_vehi){
        Lvehicule* n = creationVehicule(vehicule_id, purpose);
        n->victimes = insertionVictime(n->victimes, vic);
        n->suivant = Vliste;
        return n;
    }

    if(Vliste->id_vehi == vehicule_id){
        Vliste->victimes = insertionVictime(Vliste->victimes, vic);
        return Vliste;
    }

    Lvehicule* p = Vliste;
    while (p->suivant != NULL && p->suivant->id_vehi < vehicule_id){
        p = p->suivant;
    }
    
    if(p->suivant != NULL && p->suivant->id_vehi == vehicule_id){
        p->suivant->victimes = insertionVictime(p->suivant->victimes, vic);
    } else{
        Lvehicule* n = creationVehicule(vehicule_id, purpose);
        n->victimes = insertionVictime(n->victimes, vic);
        n->suivant = p->suivant;
        p->suivant = n;
    }

    return Vliste;
}

Arbre* ajouter(Arbre* a, int vehicule_id, int purpose, Victime vic){
    a->acdt.vehicules = insertionVehiculeEtVictime(a->acdt.vehicules,vehicule_id,purpose,vic);
    return a;
}

Arbre* insertionAVL(Arbre* a, int annee, int crash_id, int vehicule_id, Victime v, int purpose, int* h){
    if(a == NULL){
        *(h) = 1;
        Arbre* n = creationAVL(annee, crash_id);
        n = ajouter(n, vehicule_id, purpose, v);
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
            a = ajouter(a,vehicule_id,purpose,v);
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


int rechercheNoeud(Arbre *a,int annee, int crash_id){
    if(a == NULL){
        return 0;
    }
    if(annee < a->acdt.annee){
        rechercheNoeud(a->fg,annee,crash_id);
    }else if (annee > a->acdt.annee){
        rechercheNoeud(a->fd,annee,crash_id);
    } else {
        if(crash_id < a->acdt.id_acc){
            rechercheNoeud(a->fg,annee,crash_id);
        }else if (crash_id >a->acdt.id_acc){
             rechercheNoeud(a->fd,annee,crash_id);
        } else {
            return 1;
        }
    }

}

Arbre* affectationNoeud(Arbre* a, int annee, int crash_id){
    if(a == NULL){
        exit(20);
    }

    if(annee < a->acdt.annee){
        affectationNoeud(a->fg,annee,crash_id);
    }else if (annee > a->acdt.annee){
        affectationNoeud(a->fd,annee,crash_id);
    } else {
        if(crash_id < a->acdt.id_acc){
            affectationNoeud(a->fg,annee,crash_id);
        }else if (crash_id >a->acdt.id_acc){
            affectationNoeud(a->fd,annee,crash_id);
        } else {
            return a;
        }
    }

}


void texteAfficherGenre(int genre, char* texte){
    if(genre == 1){
        strcpy(texte, "Homme");
    } else if(genre == 2){
        strcpy(texte, "Femme");
    } else {
        strcpy(texte, "Non déterminé");
    }
}


void texteAfficherType(int type, int genre,char* texte){
    if(genre == 1){
        if(type == 1){
            strcpy(texte, "Conducteur");
        } else if(type == 2){
            strcpy(texte, "Passager");
        } else if(type == 3){
            strcpy(texte, "Piéton");
        } else {
            strcpy(texte, "Type non-déterminé");
        }
    } else {
        if(type == 1){
            strcpy(texte, "Conductrice");
        } else if(type == 2){
            strcpy(texte, "Passagère");
        } else if(type == 3){
            strcpy(texte, "Piétonne");
        } else {
            strcpy(texte, "Type non déterminé");
        }
    }
    
}

void texteAfficherSeverite(int severite, char* texte){
    if(severite == 1){
        strcpy(texte, "Indemne");
    } else if(severite == 2){
        strcpy(texte, "Décés");
    } else if(severite == 3){
        strcpy(texte, "Blessures graves");
    } else if(severite == 4){
        strcpy(texte, "Blessures légères");
    } else {
        strcpy(texte, "Severité non déterminée");
    }

}

void texteAfficherRaison(int purpose, char* texte){
    if(purpose == 0 || purpose == -1){
        strcpy(texte, "Non renseigné");
    } else if(purpose == 1){
        strcpy(texte, "Domicile - travail");
    } else if(purpose == 2){
        strcpy(texte, "Domicile - ecole");
    } else if(purpose == 3){
        strcpy(texte, "Courses");
    } else if(purpose == 4){
        strcpy(texte, "Déplacement professionnel");
    }else if(purpose == 5){
        strcpy(texte, "Loisirs");
    } else{
        strcpy(texte, "Autres");
    }
}

void libere_victimes(Chainon** victimes){
    Chainon* p = *(victimes);

    while(p!=NULL){
        Chainon* temp = p;
        p = p->suivant;
        free(temp);
    }
}

void liberer_vehicules(Lvehicule** vehicules){
    Lvehicule* p =*(vehicules);

    while(p!=NULL){
        Lvehicule* temp = p;
        p = p->suivant;

        libere_victimes(&temp->victimes);
        free(temp);
    }
}

void liberer_tout(Arbre** a){
    if(*(a) == NULL){
        return;
    }

    liberer_tout(&(*a)->fg);
    liberer_tout(&(*a)->fd);

    liberer_vehicules(&(*a)->acdt.vehicules);

    free(*(a));

}

int main(){
    FILE*f = fopen("sample1.txt","r");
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
    int choix_annee;
    int choix_id;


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
       }

    }

    if(data == NULL){
        printf("\n\n\nAucune donnée dans l'arbre\n\n");
        exit(14);
    }
    
    int deroulement = 1;
    int dd=0;
    char c;    
    int v = 0;
    char texte[100];
   

     while(deroulement){
             do{
            printf("Souhaitez vous consulter le récapitulatif d'un crash? (O/N) : ");
            scanf(" %c", &c);
     }while(c != 'O' && c != 'o' && c != 'N' && c != 'n');



     if(c == 'O' || c == 'o'){
            int estla = 0;
            while(!estla){
                do{
                    printf("En quelle annee c'est passé le crash que vous souhaitez consulter : ");
                    scanf("%d",&choix_annee);
                } while(choix_annee > 2024 || choix_annee < 2005);

                do{
                    printf("Saisissez l'id du crash que vous souhaitez consulter : ");
                    scanf("%d",&choix_id);
                }while(choix_id < 0);

                estla = rechercheNoeud(data,choix_annee,choix_id);
                if(!estla){
                    printf("\nCe crash n'existe pas\n\n");
                }
            }  
            
            printf("\n\n|================================================================================================================================|");
            printf("\n|============================================ Début de l'affichage pour %d : %d ============================================|", choix_annee, choix_id);
            printf("\n|================================================================================================================================|\n\n\n");


            Arbre* temp = affectationNoeud(data,choix_annee,choix_id);              
            Lvehicule* pvehi = temp->acdt.vehicules;
            int i = 1;

            while(pvehi != NULL){
                printf("\n========================= Vehicule ID : %d ==========================\n",pvehi->id_vehi);   

                texteAfficherRaison(pvehi->purpose,texte);
                printf("Raison du déplacement : %s\n", texte);

                Chainon* pvic = pvehi->victimes;
                while(pvic != NULL){
                    printf("\n------------Victime n°%d------------\n", i);

                    texteAfficherType(pvic->v.type, pvic->v.genre, texte);
                    printf("   - Type : %s\n", texte);

                    printf("   - Age : %d\n", pvic->v.age);

                    texteAfficherGenre(pvic->v.genre,texte);
                    printf("   - Genre : %s\n", texte);

                    texteAfficherSeverite(pvic->v.gravite,texte);
                    printf("   - Severite : %s\n", texte);
                    
                    pvic = pvic->suivant;
                    i++;
                }
                printf("\n====================================================================");   
                pvehi = pvehi->suivant;
            }

            printf("\n\n|================================================================================================================================|");
            printf("\n|============================================= Fin de l'affichage pour %d : %d =============================================|", choix_annee, choix_id);
            printf("\n|================================================================================================================================|\n\n\n");


        }else {
            deroulement=0;
        }
    
    }

        printf("Sortie du programme.\n\n");
        fclose(f);
        liberer_tout(&data);


        return 0;
}
