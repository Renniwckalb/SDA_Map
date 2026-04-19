#ifndef _gvar_H
#define _gvar_H


#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h> //POUR INFINITY
#include <time.h> //pour faire les benchmarks
#include "node.h"
#include "tab.h"

//graph: structure jsp comment expliquer autrement;
extern node** graph;
// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
extern int *visited;
//tableau du chemin
extern long int *chemin;
//distance du chemin parcourus
extern float *distances; // pile au lieu
//int taille du noeud
extern int n;

//les fonctions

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
void run_global_var();
//libérer mémoire
void free_var();
#endif