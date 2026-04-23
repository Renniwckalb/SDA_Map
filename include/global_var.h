#ifndef _gvar_H
#define _gvar_H


#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h> //POUR INFINITY
#include <time.h> //pour faire les benchmarks
#include "node.h"
#include "tab.h"
#include "CSRnode.h"

//graph: structure jsp comment expliquer autrement;
extern node** graph;
//graph: structure du graphe en CSR
extern CSR_graph* g;
// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
extern int *visited;
//tableau du chemin
extern long int *chemin;
//distance du chemin parcourus
extern float *distances; // pile au lieu
//int taille du noeud
extern int n;

//************************************
//*  Fonction pour Struccure base    *
//************************************

//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid);

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x);
//fonction d'affichage du chemin le plus courts
void affichage(long int end_id);
//fonction d'initialisation
void run_global_var(char* name);
//libérer mémoire
void free_var();

//************************************
//*        Fonction pour CSR         *
//************************************
// Utilitaires de gestion mémoire pour les variables utiliser version CSR

/*
* Initialise les variables globaux
* @param nb_nodes : nombre de noeuds 
*/
void init_CSR_var(char* name);

/*
* Libere l'espace des variables globaux
*/
void free_CSR_var();

void CSR_affichage(long int end);
#endif