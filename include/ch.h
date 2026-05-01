#ifndef _CH_H
#define _CH_H

#include "algo_dji.h"
#include "global_var.h"
#include <stdbool.h>

void affect_rank();
// -------------------------------------------------------
// chemiin_CH()
// Dijkstra witness search : de start_id a end_id
// en ignorant le noeud forbidden (le noeud qu'on contracte)
// et en ignorant les noeuds deja contractes
// -------------------------------------------------------
void chemiin_CH(long int start_id, long int end_id, int forbidden);
/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre c'est noeud
*/
void add_shortcut(int u_idx, int w_idx, float dist);
/*
    pour la contraction on prend un noeud et tous ces voisin et on remarque est ce que le chemin le plus court entre ces voisin passe par le noeud en question si oui on fait un shorcut sinon on en fait pas en revanche on ne peut pas prendre les noeud contracté on les "ignore";
*/
void contraction_graph();
// afficher chaque noeud contracte
void afficher_contractes();
// on fait un djikstra sur tout et on prend que les voisin qui on un rank supp
void recherche_up(long int start_id);
/*reconstruiction du chemin Reconstruit et affiche le chemin complet start -> end en passant par le noeud de jonction
ch_forward : tableau chemin du forward  (start -> jonction)
ch_backward: tableau chemin du backward (end   -> jonction)*/
void reconstruire_chemin(int jonction,long int *ch_forward, long int *ch_backward);
/*Fonction principale CH :
forward  depuis start
backward depuis end
jonction = noeud qui minimise dist_forward + dist_backward
 affichage distance + chemin */
void run_ch(long int start, long int end);
//liberation de memoire
void free_ch();

//************************************
//*        Fonction pour CSR         *
//************************************

// Attribue un rang a chaque noeud CSR (tri par degre croissant).
void CSR_affect_rank();

// -------------------------------------------------------
// chemiin_CH()
// Dijkstra witness search : de start_id a end_id
// en ignorant le noeud forbidden (le noeud qu'on contracte)
// et en ignorant les noeuds deja contractes
// -------------------------------------------------------
void CSR_chemiin_CH(long int start_id, long int end_id, int forbidden);

/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre c'est noeud
*/
void CSR_add_shortcut(int u_idx, int w_idx, float dist);

/*
    pour la contraction on prend un noeud et tous ces voisin et on remarque est ce 
    que le chemin le plus court entre ces voisin passe par le noeud en question si oui on fait un shorcut 
    sinon on en fait pas en revanche on ne peut pas prendre les noeud contracté on les "ignore";
*/
void CSR_contraction_graph();

// afficher chaque noeud contracte
void CSR_afficher_contractes();

// on fait un djikstra sur tout et on prend que les voisin qui on un rank supp
void CSR_recherche_up(long int start_id);

/*reconstruiction du chemin Reconstruit et affiche le chemin complet start -> end en passant par le noeud de jonction
ch_forward : tableau chemin du forward  (start -> jonction)
ch_backward: tableau chemin du backward (end   -> jonction)*/
void CSR_reconstruire_chemin(int jonction,long int *ch_forward, long int *ch_backward);

/*Fonction principale CH :
forward  depuis start
backward depuis end
jonction = noeud qui minimise dist_forward + dist_backward
 affichage distance + chemin */
void CSR_run_ch(long int start, long int end);

// Liberation memoire des tableaux forward/backward (CSR).
void CSR_free_ch();

// Liberation complete : free_ch + rank_ch + contracte.
void CSR_full_cleanup_ch();

void convert_dynamic_to_csr();
#endif