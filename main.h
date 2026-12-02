#include <stdlio.h>
#include <stdlib.h>


typedef struct{

} Victime;

typedef struct chainon{
    Vicime v;
    struct chainon* suivant;
} Chainon; 

typedef struct lvehicule{
    Chainon* victimes;
    struct lvehicule* suivant;
} Lvehicule;

typedef struct{
    int id;
    Lvehicule* vehicules;
} Accident;

typedef struct avl{
    Accident a;
    struct avl* fg;
    struct avl* fd;
} Avl;




