#ifndef _gvar_H
#define _gvar_H


#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h> //POUR INFINITY
#include <time.h> //pour faire les benchmarks
#include <string.h>

#include "node.h"
#include "tab.h"
#include "CSRnode.h"
/*
* Structure pour stocker les timers et le nom d'algo associer
* name     : Nom de l'algo
* time     : Temps que l'algo a pris
* start_id : Noeud de depart
* end_id   : Noeud d'arriver 
*/
typedef struct algo_time {
    char* name;
    unsigned long time;
    long int start_id;
    long int end_id;
    int visited;
} algo_time;

//************************************
//*         Variable globaux         *
//************************************
//graph: structure jsp comment expliquer autrement;
extern node** graph;
//graph: structure du graphe en CSR
extern CSR_graph* g;
// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
extern int *visited;
//tableau du chemin
extern long int *chemin;
//distance du chemin parcourus
extern float *distances; // pile au lieu
//int taille du noeud
extern int n;

// Variable globaux pour la recap

// Nombre d'algo tester
extern int nb_algo;
// Dernier element timers
extern int last;
// Tableau qui contiendra tout les timers
extern algo_time* timer_stack;

// Tableau qui stocke l'ensemble des noeuds
extern long int** key_tab;
//************************************
//*  Fonction pour Struccure base    *
//************************************

//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid);

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x);
//fonction d'affichage du chemin le plus courts
void affichage(long int end_id);
//fonction d'initialisation
void run_global_var(char* name);
//Initialise les variables globeaux
void init_global_var();
//libérer mémoire
void free_var();
//libere tout les variables globaux
void free_global_var();
//Renvoie le nombre de noeud visiter
int nb_visited();
//Reset les variables globaux
void reset_var();

//************************************
//*        Fonction pour CSR         *
//************************************
// Utilitaires de gestion mémoire pour les variables utiliser version CSR

/*
* Initialise les variables globaux
* @param nb_nodes : nombre de noeuds 
*/
void init_CSR_var(char* name);

/*
* Affiche le chemin a prendre
* @param end : Le noeud d'arriver
*/
void CSR_affichage(long int end);

//************************************
//*      Fonction pour Recap         *
//************************************

/*
* Initialise un timer et remplis les champs
*/
void init_timer(algo_time* , char* name, unsigned long time, long int start_id, long int end_id, int visited);

/*
* Libere l'espace alloué a un timer
*/
void free_timer(algo_time* t);

/*
* Initialise une premiere stack d'un element
*/
void init_timer_stack();

/*
* Ajoute un element dans la stack
*/
void add_timer(char* name, clock_t start, clock_t end, long int start_id, long int end_id, int visited);

/*
* Libere tout l'espace alloué pour la stack
*/
void free_timer_stack();

/*
* Affiche un tableau avec tout les algos et leurs temps
*/
void afficher_timer();

/*
* Exporte les resultats du benchmark dans un fichier CSV
* @param filename : Nom du fichier de sortie (ex: "benchmark.csv")
*/
void export_timer_csv(char* filename);

//************************************
//*      Fonction pour Clé           *
//************************************

/*
* Initialise le tableau des cles
* @param nb_key : Nombre de paire de clé dans le tableau
*/
void init_key_tab(int nb_key);

/*
* Libere la table de clé
* @param nb_key : Nombre de paire de clé dans le tableau
*/
void free_key_tab(int nb_key);


#endif