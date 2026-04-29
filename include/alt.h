#ifndef _alt_H
#define _alt_H

//#include "algo_dji.h"
//a_etoile (a_star_alt) version modifier a_star
//pour l'algorithme A etoile on va appliquer  avec la regle  suivante :  f(n) = g(n)+h(n) ou n  nb_relations
//g(n) : distance entre les sommet  graph -> childs.distance
//h(n) : racine carre (carre(xb - xn) + carre(yb-yn))
//graph: structure jsp comment expliquer autrement;
// f(n) = g(n)+h(n)
extern float *fl_dist;

//les landmarks (point dans le graph)
//west : x min , east : x max
//sud : y min , nord : y max
extern long int west , east;
extern long int sud, nord;
//une matrice qui stocke la distance entre les landmarks et les id du graph
//0: west, 1:sud, 2:east et 3:nord
extern float **landmark;


//fonction pour retrouver le min/max  des  x et y
void max_min();
//fonction de calcule et stockage de la distance entre point i et les landmarks
void fill_landmark(long int lid, int l);
//fonction d'application de fill_landmark sur nos landmark
void dist_lmark();

//Meme chose qu'au dessus pour CSR
void CSR_fill_landmark(long int lid, int l);
void CSR_dist_lmark();
//fonction de calcule de h(n)
//h(v,t)=max |d(l,t) − d(l,v)|; l∈L
//v: sommet courant
//t : sommet d'arrivé
//l : landmark
float h_alt(int v , int t);


//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindista();

//fonction pour mettre à jour les distances des voisins de y
//et les f_dist
void min_enfanta(int y,int end_index);

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_alt (long int start_id, int e_id);

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void alt (long int start_id, long int end_id);

//fonction d'inisialisation de pretretement
void run_pre();

//fonction pour lancer l'algo
void run_alt_algo(long int start,long int end);
//libérer mémoire
void free_fl();
void free_alt();
//CSR fonctions
//fonction mindista de CSR
int CSR_mindista();
//fonction de min_enfanta de CSR
void CSR_min_enfanta(int y,int end_index);
//fonction init alt pour CSR
void CSR_init_alt (long int start_id, int e_id);
//fonction alt pour CSR
void CSR_alt (long int start_id, long int end_id);
//fonction d'inisialisation de pretretement pour CSR
void CSR_run_pre();
//fonction pour lancer l'algo astar alt CSR
void CSR_run_alt_algo(long int start,long int end);

#endif