#ifndef _star_H
#define _star_H


#include "global_var.h"
//a_etoile (a_star) version modifier djikstra
//pour l'algorithme A etoile on va appliquer  avec la regle  suivante :  f(n) = g(n)+h(n) ou n  nb_relations
//g(n) : distance entre les sommet  graph -> childs.distance
//h(n) : racine carre (carre(xb - xn) + carre(yb-yn))
//graph: structure jsp comment expliquer autrement;
// f(n) = g(n)+h(n)
extern float *f_dist;


//les fonctions

//fonction de calcule de
// h(n) : racine carre (carre(xb - xn) + carre(yb-yn))
float h(int id_start , int id_end);
// Meme chose pour CSR
float h_CSR(int id_start , int id_end);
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

//fonction pour lancer l'algo
void run_astar_algo(long int start,long int end);
//libérer mémoire
void free_star();

//fonction mindist de CSR
int CSR_mindist();

//fonction de min_enfant de CSR
void CSR_min_enfant(int y_idx,int end_index);

//fonction init astar pour CSR
void CSR_init_astar (long int start_id, int e_id);

//fonction astar pour CSR
void CSR_astar (long int start_id, long int end_id);

//fonction pour lancer l'algo astar CSR
void CSR_run_astar_algo(long int start,long int end);
#endif