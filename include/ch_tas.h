#ifndef _chtas_H
#define _chtas_H

#include <stdbool.h>
#include "tas.h"
#include "global_var.h"

float *dist_forward;
float *dist_backward;
long int *ch_forward;
long int *ch_backward;
// les fonctions

// une fonction qui Elle parcourt tous les sommets
// et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
// si -1 y a plus d'enfant
// int mindistd();

// fonction pour mettre à jour les distances des voisins de y
// void min_enfantd(int y);
int tas_estimate_shortcuts(int v_idx);
void tas_affect_rank();
void tas_contraction_graph();
void tas_add_shortcut(int u_idx, int w_idx, float dist);
void tas_chemiin_CH(long int start_id, long int end_id, int forbidden);
void tas_afficher_contractes();
void tas_recherche_up(long int start_id);
void tas_reconstruire_chemin(int jonction, long int start, long int *ch_forward, long int *ch_backward);
void run_tas_ch(long int start, long int end);
//liberation de memoire
void free_tas_ch();
// fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
// void init_djikstra(long int start_id);

// fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
// void djikstra(long int start_id, long int end_id);

// fonction pour lancer l'algo
// void run_dji_algo(long int start, long int end);
/*
    * Partie Structure CSR
    */


#endif