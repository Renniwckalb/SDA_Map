#ifndef _djikstra_H
#define _djikstra_H
#include "CSRnode.h"

//#include "global_var.h"
//les fonctions

//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindistd();

//fonction pour mettre à jour les distances des voisins de y
void min_enfantd(int y);

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_djikstra (long int start_id);

//fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
void djikstra (long int start_id, long int end_id);

//fonction pour lancer l'algo
void run_dji_algo(long int start,long int end);

// Initialise les tableaux de travail pour une requête spécifique
void CSR_init_djikstra(long int start_id);

// Coeur de l'algorithme de Dijkstra sur structure CSR
void CSR_djikstra(long int start_id, long int end_id);

// Fonction de lancement et d'affichage des résultats
void CSR_run_dji_algo(long int start, long int end);

// Recherche naïve de la distance minimale (Baseline)
int CSR_mindistd();

// Relaxation des arêtes via l'accès direct CSR
void CSR_min_enfantd(int y_index);


#endif