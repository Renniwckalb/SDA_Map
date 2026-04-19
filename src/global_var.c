#include "global_var.h"
#include "node.h"
#include "tab.h"
//graph: structure jsp comment expliquer autrement;
node** graph;
// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
int *visited;
//tableau du chemin
long int *chemin;
//distance du chemin parcourus
float *distances; // pile au lieu
//int taille du noeud
int n;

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
void run_global_var(){
    // creation du node (ouverture et lecture)
    FILE *fnode = fopen("../data/noeuds_villetaneuse.csv", "r");
    FILE *farret = fopen("../data/aretes_villetaneuse.csv", "r");
    if (!fnode || !farret) {
        printf("ERREUR fichiers\n");
        return;
    }
    n = number_lines(fnode)-1;
    printf("n = %d\n", n);
    rewind(fnode);
    // initiation du graphe
    graph = csv_to_node(fnode, farret);
    // fermeture
    fclose(fnode);
    fclose(farret);

    //allocation de memoire
    visited   = calloc(n, sizeof(int));
    chemin    = malloc(n * sizeof(long int));
    distances = malloc(n * sizeof(float));
}
//libérer mémoire
void free_var(){
    free(graph);
    graph = NULL;

    free(visited);
    visited = NULL;

    free(chemin);
    chemin = NULL;

    free(distances);
    distances = NULL;

    n = 0;
}