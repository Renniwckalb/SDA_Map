#ifndef _chtas_H
#define _chtas_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "tas.h"
#include "global_var.h"
#include "tas.h"
#include "node.h"
#include "tab.h"
#include "algo_dji_tas.h"




// les fonctions

// fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
// void init_djikstra(long int start_id);

// fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
// void djikstra(long int start_id, long int end_id);

// fonction pour lancer l'algo
// void run_dji_algo(long int start, long int end);

// une fonction qui Elle parcourt tous les sommets
// et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
// si -1 y a plus d'enfant
// int mindistd();

// fonction pour mettre à jour les distances des voisins de y
// void min_enfantd(int y);
void tas_affect_rank();
void tas_contraction_graph();
void tas_add_shortcut(int u_idx, int w_idx, float dist);
void tas_chemiin_CH(long int start_id, long int end_id, int forbidden);
void tas_afficher_contractes();
void tas_recherche_up(long int start_id);
void tas_reconstruire_chemin(int jonction,long int *ch_forward, long int *ch_backward);
void tas_run_ch(long int start, long int end);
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
//fonction pour mettre à jour les distances des voisins de y
// void min_enfantd(int y);
void CSR_tas_affect_rank();
void CSR_tas_contraction_graph();
void CSR_tas_add_shortcut(int u_idx, int w_idx, float dist);
void CSR_tas_chemiin_CH_CSR(long int start_id, long int end_id, int forbidden);
// void afficher_contractes();
void CSR_tas_recherche_up(long int start_id);
void CSR_tas_reconstruire_chemin(int jonction, long int *ch_forward, long int *ch_backward);
void CSR_tas_run_ch(long int start, long int end);

//liberation de memoire
void tas_ch_free();

void convert_dynamic_to_csr_tas();

// fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
// void init_djikstra(long int start_id);

// fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
// void djikstra(long int start_id, long int end_id);

// fonction pour lancer l'algo
// void run_dji_algo(long int start, long int end);

#endif