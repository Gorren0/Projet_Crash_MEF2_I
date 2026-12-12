#include "main.h"

int min1(int a, int b){   //ensemble de fonction  utile pour faire les rotations de l'AVL tout en gardant le bon équilibre(eq)
    return (a > b) ? b:a;
}

int min2(int a,int b,int c){//idem
    if(a <= b && a <= c){
        return a;
    } else if(b <= a && b <= c){
        return b;
    } else {
        return c;
    }
}

int max1(int a,int b){ //idem
    return (a > b) ? a:b;
}

int max2(int a,int b,int c){//ide
    if(a >= b && a >= c){
        return a;
    } else if(b >= a && b >= c){
        return b;
    } else {
        return c;
    }
}

Arbre* RD(Arbre* a){ //rotation droite
    Arbre* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - min1(eq_p,0) + 1;
    pivot->eq = max2(eq_a+2,eq_a+eq_p+2,eq_p+1);
    
    return pivot;
}

Arbre* RG(Arbre* a){//rotation gauche
    Arbre* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - max1(eq_p,0) -1;
    pivot->eq = min2(eq_a-2,eq_a+eq_p-2,eq_p-1);
    
    return pivot;
}

Arbre* DRD(Arbre* a){//double rotation droite
    a->fg = RG(a->fg);
    a = RD(a);

    return a;
}

Arbre* DRG(Arbre* a){//double rotation gauche 
    a->fd = RD(a->fd);
    a = RG(a);

    return a;
}

Arbre* equilibre(Arbre* a){ //fonction d'equilibre (tres tres importante pur l'avl et qui nous a poser beaucoup de probleme)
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


Chainon* creationVictime(Victime vic){ //rempli les infos dans un chainons sur une victime en fonction des infos de cette victime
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

Chainon* insertionVictime(Chainon* LVictime, Victime vic){ //insert les chainons de vicime dans une liste chainée de victime
    Chainon* n = creationVictime(vic);
    if(LVictime == NULL){
        return n;
    }
    n->suivant = LVictime;
    return n;
}

Lvehicule* creationVehicule(int vehicule_id, int purpose){ //rempli les infos dans un chainon sur un vehicule en fonction de l'id du vvehicule et la raison pour laquelle il était sur la route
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

Lvehicule* insertionVehiculeEtVictime(Lvehicule* Vliste, int vehicule_id, int purpose, Victime vic){ //articule les deux fonction précédente pour avoir chaque victime dans le bon vehicule, les véhicules sont rangés par ordre croissant en fonction de l'id
    if(Vliste == NULL || vehicule_id < Vliste->id_vehi){ //cas où est la liste est vide ou si le véhicule est rajouté au début 
        Lvehicule* n = creationVehicule(vehicule_id, purpose);
        n->victimes = insertionVictime(n->victimes, vic);
        n->suivant = Vliste;
        return n;
    }

    if(Vliste->id_vehi == vehicule_id){ //si le vehicule est déjà le premier chainon, on ajoute la victime à ce vehicule
        Vliste->victimes = insertionVictime(Vliste->victimes, vic);
        return Vliste;
    }

    Lvehicule* p = Vliste;
    while (p->suivant != NULL && p->suivant->id_vehi < vehicule_id){//parcourt la liste chainée de vehicule pour trouver le bon emplacement pour le nouveau vehicule 
        p = p->suivant;
    }
    
    if(p->suivant != NULL && p->suivant->id_vehi == vehicule_id){//cas où le véhicule exsite déjà dans le chainon suivant, on rajoute la victime dedans 
        p->suivant->victimes = insertionVictime(p->suivant->victimes, vic);
    } else{//rajout à la fin ou entre deux chainons
        Lvehicule* n = creationVehicule(vehicule_id, purpose);
        n->victimes = insertionVictime(n->victimes, vic);
        n->suivant = p->suivant;
        p->suivant = n;
    }

    return Vliste;
}

Arbre* ajouter(Arbre* a, int vehicule_id, int purpose, Victime vic){//ajoute un vehicule et une victime à l'arbre (utile pour insertionAVL)
    a->acdt.vehicules = insertionVehiculeEtVictime(a->acdt.vehicules,vehicule_id,purpose,vic);
    return a;
}

Arbre* insertionAVL(Arbre* a, int annee, int crash_id, int vehicule_id, Victime v, int purpose, int* h){//On regarde l'année puis on fait de meme avec l'id
    if(a == NULL){
        *(h) = 1;
        Arbre* n = creationAVL(annee, crash_id);
        n = ajouter(n, vehicule_id, purpose, v);
        return n;
    }
    if(annee < a->acdt.annee){
        a->fg = insertionAVL(a->fg,annee,crash_id,vehicule_id,v,purpose,h);
        *(h) = -*(h); //si on va à gauche, on inverse le signe de h 
    } else if(annee > a->acdt.annee){
       
        a->fd = insertionAVL(a->fd,annee,crash_id,vehicule_id,v,purpose,h);
    } else {
        if(crash_id < a->acdt.id_acc){      
            a->fg = insertionAVL(a->fg,annee,crash_id,vehicule_id,v,purpose,h);
            *(h) = -*(h);//idem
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


int rechercheNoeud(Arbre *a,int annee, int crash_id){//permet de savoir si un crash existe dans l'arbre ou non
    if(a == NULL){
        return 0;
    }
    if(annee < a->acdt.annee){
        return rechercheNoeud(a->fg,annee,crash_id);
    }else if (annee > a->acdt.annee){
        return rechercheNoeud(a->fd,annee,crash_id);
    } else {
        if(crash_id < a->acdt.id_acc){
            return rechercheNoeud(a->fg,annee,crash_id);
        }else if (crash_id >a->acdt.id_acc){
             return rechercheNoeud(a->fd,annee,crash_id);
        } else {
            return 1;
        }
    }

}

Arbre* affectationNoeud(Arbre* a, int annee, int crash_id){//on affecte le le crash au bon noeud pour pouvoir afficher les infos
    if(a == NULL){
        exit(20);
    }

    if(annee < a->acdt.annee){
        return affectationNoeud(a->fg,annee,crash_id);
    }else if (annee > a->acdt.annee){
        return affectationNoeud(a->fd,annee,crash_id);
    } else {
        if(crash_id < a->acdt.id_acc){
            return affectationNoeud(a->fg,annee,crash_id);
        }else if (crash_id >a->acdt.id_acc){
            return affectationNoeud(a->fd,annee,crash_id);
        } else {
            return a;
        }
    }

}


void texteAfficherGenre(int genre, char* texte){//plusieurs fonction d'affichage
    if(genre == 1){
        strcpy(texte, "Homme");
    } else if(genre == 2){
        strcpy(texte, "Femme");
    } else {
        strcpy(texte, "Non déterminé");
    }
}

void texteAfficherType(int type, int genre,char* texte){//change le txt si la personne est un h ou une f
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

void libere_victimes(Chainon** victimes){//fonction pour liberer la mémoire allouée (idem pour les 2 suivantes)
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

int run_crash_data(char * nom_fichier){//lancer le programme et le fichier .csv
    FILE*f = fopen(nom_fichier,"r");
    if(f == NULL){
        printf("erreur1");
        exit(1); 
    }
    char tmp[1000];//toutes les variables à stocker du fichier csv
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

    fgets(tmp,999,f);//enleve la 1ere ligne car inutile
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&vehicule_id,&temp,&type,&severite,&genre,&naissance,&purpose)==9){
        if(annee-naissance < AGE_MAX && annee-naissance >= 0){
            
            Vtemp.type = type;
            Vtemp.genre = genre;
            Vtemp.age = annee-naissance;
            Vtemp.gravite = severite;
            data = insertionAVL(data, annee, collision_id, vehicule_id, Vtemp, purpose, &h);//stockage de toute les infos de chaque ligne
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

     if(lire_oui_non("Souhaitez vous consulter le récapitulatif d'un crash? (O/N) : ")){
            int estla = 0;
            while(!estla){
                choix_annee=lire_entier_borne("En quelle annee c'est passé le crash que vous souhaitez consulter",2005,2024);//fonction de verif_respons
                
                choix_id=lire_entier_borne("Saisissez l'id du crash que vous souhaitez consulter" ,0,99999999);
                
                estla = rechercheNoeud(data,choix_annee,choix_id);
                if(!estla){
                    printf("\nCe crash n'existe pas\n\n\n");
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

                    texteAfficherType(pvic->v.type, pvic->v.genre, texte);//on affiche chacune des infos des victimes stocker precedement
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
