#ifndef TAB_H
#define TAB_H

#include <stdio.h>
#include <stdlib.h>
#include "node.h"

/*
* Creer un tableau de noeud en ajoutant la table du tableau au debut
* @param tab  : le tableau de node a convertir
* @param size : la taille du tableau
* @return     : le tableau de noeud avec en indice -1 sa taille
*/
node** create_table(node** tab, int size);

/*
* Renvoie la taille du tableau selon ce qui est renseigner
* @param tab : le tableau cibler
* @return    : la taille du tableau
*/
size_t getsize(node** tab);

/*
* Affiche tout les elements du tableau
* @param tab : le tableau cibler
*/
void afficher_tab(node** tab);

/*
* Detruis le tableau
* @param tab : le tableau cibler
*/
void destroy_tab(node** tab);
#endif