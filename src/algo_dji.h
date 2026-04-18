#ifndef _djikstra_H
#define _djikstra_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h> //POUR INFINITY
#include <time.h> //pour faire les benchmarks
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

//les fonctions

//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid);

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x);

//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindist();

//fonction pour mettre à jour les distances des voisins de y
void min_enfantd(int y);

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_djikstra (long int start_id);

//fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
void djikstra (long int start_id, long int end_id);

//fonction d'affichage du chemin le plus courts
void affichage(long int end_id);
//fonction pour lancer l'algo
//void run_dji_algo(long int start,long int end);

#endif