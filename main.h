#include<stdlib.h>
#include<stdio.h>

typedef struct chainon{
    Age data;
    struct chainon *suivant;
    int age;
}Chainon;

typedef struct{
    int h_pieton;  
    int f_pieton;
    int h_passager;
    int h_conducteur;
    int f_passager;
    int f_conducteur;
    int nd;   
}Age;

Chainon *creationChainon(int age);
