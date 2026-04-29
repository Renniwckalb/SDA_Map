#ifndef _djikstratas_H
#define _djikstratas_H
#include "tas.h"
// #include "global_var.h"
// les fonctions

// fonction pour mettre à jour les distances des voisins de y
void min_enfantdt(int y, heap *h);

// fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_tas_djikstra(long int start_id, heap *h);

// fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
void tas_djikstra(long int start_id, long int end_id);

// fonction pour lancer l'algo
void run_tas_dji_algo(long int start, long int end);

//fonction CSR
//fonction min_enfantdt pour CSR
void CSR_min_enfantdt(int y_idx,heap *h);
//fonction init djikstra pour CSR
void CSR_init_tas_djikstra(long int start_id,heap *h);
//fonction d'implementation de l'algo djikstra pour CSR
void CSR_tas_djikstra(long int start_id, long int end_id);
//fonction pour lancer l'algo pour CSR
void CSR_run_tas_djikstra(long int start, long int end);

#endif