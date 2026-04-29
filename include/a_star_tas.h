#ifndef _tasstar_H
#define _tasstar_H

#include "global_var.h"
#include "tas.h"
#include <time.h>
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

//fonction pour mettre à jour les distances des voisins de y
//et les f_dist
void min_enfantt(int y,int end_index, heap *h);

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_tas_astar (long int start_id, int e_id, heap *h);

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void tas_astar (long int start_id, long int end_id);

//fonction pour lancer l'algo
void run_tas_astar_algo(long int start,long int end);
//libérer mémoire
void free_tas_star();

//fonction de CSR

//fonction de min_enfant de CSR
void CSR_min_enfantt(int y_idx,int end_index, heap *h);

//fonction init astar pour CSR
void CSR_init_tas_astar (long int start_id, int e_id, heap *h);

//fonction astar pour CSR
void CSR_tas_astar (long int start_id, long int end_id);

//fonction pour lancer l'algo astar CSR
void CSR_run_tas_astar_algo(long int start,long int end);
#endif