#include "main.h"

int lire_oui_non(char * prompt){
    char reponse[100];
    char *ptr;

    while(1){
        printf("%s",prompt); //affiche msg
        if(fgets(reponse, sizeof(reponse),stdin)== NULL){//lecture de la ligne
            printf("Erreur lecture\n");
            continue;//on recommence directement
        }
        if(strchr(reponse, '\n')==NULL){
            int ch;
            while((ch=getchar())!= '\n' && ch!=EOF){}//vide le reste de la ligne
        }
        ptr=reponse;
        while(*ptr==' '||*ptr=='\t'){ptr++;}//ignore les espaces et tabulation

        if(*ptr=='\0'||*ptr=='\n' || *ptr=='\r'){//si il tape des espaces ou entre directement
            printf("\033[31mUniquement O ou N.\n\033[0m\n");
            continue;
        }
        char choix=*ptr;//premier caractere utile
        ptr++;//on avance

        while(*ptr==' '||*ptr=='\t'){ptr++;}//ignore les espaces et tabulation apres le choix

        if(*ptr!='\n'&&*ptr!='\r' && *ptr!='\0'){//regarde si il reste des choses apres le choix
            printf("\033[31mUniquement O ou N.\n\033[0m\n");
            continue;
        }
        if(choix =='o' || choix=='O'){
            return 1;
        }
        else if(choix=='n' || choix=='N'){
            return 0;
        }
        printf("\033[31mReponse invalide, uniquement O ou N.\n\033[0m\n");
    }
}

int lire_entier_borne(char * prompt,int min ,int max){
    char reponse[100];
    char *ptr;
    char*fin;
    int val;
    while(1){
        printf("%s : ", prompt);
        if(fgets(reponse, sizeof(reponse),stdin)== NULL){//lecture de la ligne
            printf("Erreur lecture\n");
            continue;//on recommence directement
        }
        if(strchr(reponse, '\n')==NULL){
            int ch;
            while((ch=getchar())!= '\n' && ch!=EOF){}//vide le reste de la ligne
        }
        ptr=reponse;
        while(*ptr==' '||*ptr=='\t'){ptr++;}//ignore les espaces et tabulation

        if(*ptr=='\0'||*ptr=='\n' || *ptr=='\r'){//si il tape des espaces ou entre directement
            printf("\033[31mEntrez nombre entre %d et %d.\033[0m\n", min, max);
            continue;
        }

        val=(int)strtol(ptr,&fin,10);//permet de convertir la valeur recu en ASCII en int
        if(fin==ptr){//aucun chiffre n'a ete lu
            printf("\033[31mEntrez nombre entre %d et %d.\n\033[0m\n", min, max);
            continue;
        }
        while(*ptr==' '||*ptr=='\t'){ptr++;}//ignore les espaces et tabulation
        
        if(*fin!='\n'&& *fin!='\r' && *fin!='\0'){//regarde si il reste des choses apres le chiffre
            printf("\033[31mEntrez nombre entre %d et %d.\033[0m\n", min, max);
            continue;
        }
        if(val<min || max<val){
            printf("\033[31mUniquement un nombre entre %d et %d.\033[0m\n", min, max);
            continue;
        }
        return val;
    }

}
