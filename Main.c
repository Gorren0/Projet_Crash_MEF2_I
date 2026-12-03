Arbre* RD(Arbre* a){
    Arbre* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - min(eq_p,0) + 1;
    pivot->eq = max(eq_a+2,eq_a+eq_p+2,eq_p+1);
    
    return a;
}

Arbre* RG(Arbre* a){
    Arbre* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->eq = eq_a - max(eq_p,0) -1;
    pivot->eq = min(eq_a-2,eq_a+eq_p-2,eq_p-1);
    
    return a;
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
        if(a->fg->eq == 1){
            a = DRD(a);
        } else if(a->fg->eq == -1){
            a = RD(a);
        }
    }
    if(a->eq == 2){
        if(a->fd->eq == 1){
            a = RG(a);
        } else if(a->fd->eq == -1){
            a = DRG(a);
        }
    }
    return a;
}

Arbre* insertionAVL(Arbre* a, int e, int* h){
    if(a == NULL){
        *(h) = 1;
        return creationArbre(e);
    }
    if(e < a->data){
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
