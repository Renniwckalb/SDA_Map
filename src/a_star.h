#ifndef _star_H
#define _star_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h> //POUR INFINITY
#include <time.h> //pour faire les benchmarks
#include "node.h"
#include "tab.h""
//a_etoile (a_star) version modifier djikstra
//pour l'algorithme A etoile on va appliquer  avec la regle  suivante :  f(n) = g(n)+h(n) ou n  nb_relations
//g(n) : distance entre les sommet  graph -> childs.distance
//h(n) : racine carre (carre(xb - xn) + carre(yb-yn))
//graph: structure jsp comment expliquer autrement;
node** graph;
// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
int *visited;
//tableau du chemin
long int *chemin;
//distance du chemin parcourus
float *distances;
// f(n) = g(n)+h(n)
float *f_dist;
//int taille du noeud
int n;

//les fonctions

//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid);
//fonction de calcule de
// h(n) : racine carre (carre(xb - xn) + carre(yb-yn))
float h(int id_start , int id_end);

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x);

//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant

int mindist();

//fonction pour mettre à jour les distances des voisins de y
//et les f_dist
void min_enfant(int y,int end_index);

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_astar (long int start_id, int e_id);

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void astar (long int start_id, long int end_id);

//fonction d'affichage du chemin le plus courts
void affichage(long int end_id);

//fonction pour lancer l'algo
void run_astar_algo(long int start,long int end);

#endif