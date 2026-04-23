#include "global_var.h"
#include "node.h"
#include "CSRnode.h"
#include "tab.h"
//graph: structure jsp comment expliquer autrement;
node** graph;

//Graphe principal en CSR 
CSR_graph* g;

// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
int *visited = NULL;
//tableau du chemin
long int *chemin = NULL;
//distance du chemin parcourus
float *distances = NULL; // pile au lieu
//int taille du noeud
int n;

//************************************
//*  Fonction pour Struccure base    *
//************************************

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
void run_global_var(char* name){

    char pnode[256], parret[256];
    sprintf(pnode, "./data/noeuds_%s.csv", name);
    sprintf(parret, "./data/aretes_%s.csv", name);

    // creation du node (ouverture et lecture)
    FILE *fnode = fopen(pnode, "r");
    FILE *farret = fopen(parret, "r");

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

//************************************
//*        Fonction pour CSR         *
//************************************

// Utilitaires de gestion mémoire pour ces variables
void init_CSR_var(char* name){
    g = load_graph(name);
    visited = malloc(sizeof(int) * g->nb_nodes);
    chemin = malloc(sizeof(long int) * g->nb_nodes);
    distances = malloc(sizeof(float) * g->nb_nodes);
}

void free_CSR_var(){
    destroy_graph(g);
    free(visited);
    free(chemin);
    free(distances);
}

void CSR_affichage(long int end_id){
    int ed = find_node_index(g, end_id);
    if(chemin[ed] == -1){
        printf("%ld", end_id);
        return;
    }
    CSR_affichage(chemin[ed]);
    printf("->%ld", end_id);
}