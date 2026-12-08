#include "crash.h"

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

Avl* insertionAVL(Arbre* a, int annee, int id, int vehicule_id, Victime c, int* h){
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


    Victime v;

    /*

    fgets(tmp,999,f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee,&collision_id,&vehicule_id,&temp,&type,&severite,&genre,&naissance,&purpose)==9){
       
    Avl* n = insertionCroissante(&pliste,annee-naissance);
      if(genre==1){
        n.victime.est_h++;
      }
      else if(genre==2){
        n.victime.est_f++;
      }
      else{
        n.victime.non_def++;
      }
      n.victime.age=annee-naissance;
      if(severite==1){
        n.victime.indemn++;
      }
      if(severite==2){
        n.victime.dead++;
      }
      if(severite==3){
        n.victime.hurt_small++;
      }
      if(severite==4){
        n.victime.hurt_big++;
      }
     }


    

    return a;*/


    return  0;
}


