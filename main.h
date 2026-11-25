#include<stdlib.h>
#include<stdio.h>

typedef struct chainon{
    Age data;
    struct chainon *suivant;
    int age;
}Chainon;

typedef struct{
    int h;  
    int f;
    int nb;
    int pieton;
    int passager;
    int conducteur;    
}Age;

Chainon *creationChainon(int age);
