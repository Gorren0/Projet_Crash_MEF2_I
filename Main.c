#include<stdlib.h>
#include<stdio.h>

Avl *rotationDroite(Avl *a){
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

Avl *insertionAVL(Avl *a,int e,int *h){
if(a==NULL){
        *h=1;
        return creationArbre(e);
}
else if(e<a->elemt){
     a->fg=insertionAVL(a->fg,e,h);
        *h=-*h;
}
       

    else if(e>a->elemt){
        a->fd=insertionAVL(a->fd,e,h);
    }
        else{
        *h=0;
        return a;
}   
    
if(*h!=0){
    a->eq=a->eq+*h;
    a=equilibrage(a);
    if(a->eq==0){
        *h=0;
    }
        else{
     *h=1;   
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
    Chainon* pliste=NULL;
  
    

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


      while(deroulement){
    do{
            printf("Souhaitez vous rechercher les donnees liee à un crash ? (Y/N) : ");
            scanf(" %c", &c);
        } while(c != 'Y' && c != 'y' && c != 'N' && c != 'n');
        if(c == 'Y' || c == 'y'){
            do{
            printf("de quelle annee est le crash que vous souhaitez etudier\n");
            scanf("%d",&annee1);
        }while(annee1>=2005 && annee1<=2024);
               
        do{
            printf("saisissez l'id du crash que vous souhaitez étudiez");
            scanf("%d",&choix0);
        }while(choix0>0 && choix0<=id_max);
        

    }  
      }
    }
    {
            printf("\nSortie du programme");
            deroulement = 0;
        }
        return 0;
    }
    return a;
}
