#include "global_var.h"

//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid){
    for (int i=0; i< n; i++){
        if(graph[i]->id == lid){
            return i;
        }
    }
    return -1; //sinon
}

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x){
    visited [x] = 1;
}
//fonction d'affichage du chemin le plus courts
void affichage(long int end_id){
    int ed = switch_id(end_id);
    if(chemin[ed] == -1){
        printf("%ld", end_id);
        return;
    }
    affichage(chemin[ed]);
    printf("->%ld", end_id);
}
//fonction d'initialisation
void run_global_var();