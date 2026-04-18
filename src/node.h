#ifndef _NODE_H
#define _NODE_H

#include <stdio.h>
/*
* Struture d'une relation
* Utiliser pour lister les relations qu'un noeud possede
* Sera seulement utiliser dans la structure noeud
* end_id   : id du point d'arriver
* distance : la distance entre l'id de depart et l'id d'arriver
*/
typedef struct relation {
    long int end_id;
    float distance;
} relation;

/*
* Structure d'une noeud
* id           : identifiant du noeud
* x            : position x
* y            : position y
* nb_relations : nombre de relation que ce noeud possede
* childs       : un tableau de relation que ce noeud possede 
*/
typedef struct node {
    long int id;
    float x;
    float y;
    int nb_relations;
    relation *childs;
} node;

/*
* Initialise et alloue l'espace un noeud vide
* @return : Noeud initialiser vide
*/
node *init_node();

/*
* Detruis un noeud
* @param noeud : Le noeud a detruit 
*/
void destroy_node(node** noeud);

/*
* Creer un tableau ou il y a toute les relations que le noeud a, et compte le nombre de relation existant
* @param target_id : id du noeud ou on cherche les relations
* @param f         : fichier qui contient toutes les relations des noeuds
* @param count     : variable pointeur compte le nombre total de relation
* @return          : un tableau alloué et remplis de relation
*/
relation* search_child(long int target_id, FILE* f, int* count);

/*
* Depuis une ligne creer un noeud et de ces relations
* ex de ligne : "13672154836,48.9591964,2.3414276"
* @param line : la ligne a parser
* @param f    : fichier qui contient toute les relations des noeuds
* @return     : un noeud remplis avec toutes ces informations
*/
node* create_node (char* line, FILE* f);

/*
* S'occupe de l'affichage d'un noeud, avec toute les informations
* @param : Le noeud a afficher
*/
void afficher_noeud(node* n);

/*
* Compte le nombre de ligne d'un fichier
* @param f : le fichier a compter le nombre de ligne
* @return : nombre de ligne du fichier f
*/
int number_line(FILE* f);

/*
* Creer un tableau de noeud a partir de fichier csv
* @param fnode  : fichier csv contenant les noeuds (noeud id, x, y)
* @param farret : fichier csv contenant les relations (noeud id depart, noeud id arrive, distance)
* @return       : le tableau de noeud apres parsing
*/
node** csv_to_node(FILE* fnode, FILE* farret);

/*
* Fonction qui s'occupe d'ouvrir les fichiers pour l'utilisation de csv_to_node a partir d'un nom de region
* Ainsi creer un tableau comportant tout les noeuds
* @param name : nom de la region à traiter
* @return       : le tableau de noeud apres parsing
*/
node** parse(char* name);
#endif