#ifndef _CSRNODE_H
#define _CSRNODE_H

#include <stdio.h>


//************************************
//*            Structure             *
//************************************

/*
* Struture d'une relation
* Utiliser pour lister les relations qu'un noeud possede
* Sera seulement utiliser dans la structure noeud
* end_id   : id du point d'arriver
* distance : la distance entre l'id de depart et l'id d'arriver
*/
typedef struct CSR_relation {
    long int end_id;
    float distance;
} CSR_relation;

/*
* Structure d'une noeud
* id           : identifiant du noeud
* x            : position x
* y            : position y
* nb_relations : nombre de relation que ce noeud possede
*/
typedef struct CSR_node {
    long int id;
    float x;
    float y;
} CSR_node;

/*
* Graph de la carte
* nb_nodes       : Nombre de noeud
* nb_edges       : Nombre d'arrete
* nodes          : Tableau de l'esemble des noeuds
* offsets        : Index du premier voisin du noeud i
* all_edges      : Tableau de toute les relations
*/
typedef struct CSR_graph {
    int nb_nodes;
    int nb_edges;
    CSR_node *nodes;
    int *offsets;
    CSR_relation *all_edges;
} CSR_graph;


//************************************
//*     FONCTION Utilitaire Perso    *
//************************************


/*
* Compte le nombre de ligne d'un fichier
* @param f : le fichier a compter le nombre de ligne
* @return  : nombre de ligne du fichier f
*/
int CSR_number_line(FILE* f);

/* 
* Fonction de comparaison pour trier par ID
* @param a : Premier element soumis a la comparaison
* @parma b : Second element soumis a la comparaison
* @return  : 1 si a>b, -1 si b>a sinon 0 si a=b
*/
int compare_nodes(const void* a, const void* b);

/*
* Fonction pour trouver l'index interne à partir de l'ID réel
* @param g      : Le graphe ou on recherche l'id
* @param target : l'id cible a retrouver
* @return       : l'id interne, si id n'existe pas retourne -1
*/
int find_node_index(CSR_graph* g, long int target);


//************************************
//*        FONCTION PARSING          *
//************************************


/*
* Alloue l'espace necessaire pour un graphe
* @param nb_nodes : Nombre de noeuds du graphe
* @param nb_edges : Nombre d'arrete du graphe
*/
CSR_graph* init_graph(int nb_nodes, int nb_edges);

/*
* Initialise et remplis tout les champs d'un graphe a partir de 2 fichiers CSV
* @param name : Nom de la region a parser (Note : Il faut que les fichiers CSV existe dans un dossier data)
* @return     : Un graph completement remplis
*/
CSR_graph* load_graph(char* name);

/*
* Libere toute les espaces alloué du graphe
* @param g : Le graphe a liberer et suprimé
*/
void destroy_graph(CSR_graph* g);


//************************************
//* FONCTION Utilitaire Utilisateur  *
//************************************


/*
* Renvoie le nombre de voisins qu'un CSR_node possede
* @param g    : Le graphe ou se trouve le CSR_node
* @param CSR_node : L'id du CSR_node
* @return     : Retourne le nombre de voisins, si l'id du CSR_node renseigner est invalide renvoie -1
*/
int get_nb_voisin(CSR_graph* g, long int CSR_node);

/*
* Renvoie un pointeur vers le premier voisin d'un noeud
* Exemple pour naviguer parmis les voisins :
* int nb = get_nb_voisin(g, g->nodes[i].id);
* relation* voisin = get_voisin(g, g->nodes[i].id);           
* for(int i = 0; i<nb; i++){
*   printf("  -> Voisin: ID %ld | Distance: %.2f\n", 
*       voisin[i].end_id, 
*       voisin[i].distance);
* }
* @param g    : Le graphe ou se trouve le CSR_node
* @param CSR_node : L'id du CSR_node
* @return     : Retourne le pointeur, sinon NULL
*/
CSR_relation* get_voisin(CSR_graph* g, long int CSR_node);

/*
* Effectue un printf qui liste la totalite des noeuds et de leurs voisins
* A stocker le resultat dans un fichier txt pour avoir une meilleur visibilite
* @param g : Le graphe a afficher
*/
void afficher_graph(CSR_graph* g);
#endif