#ifndef TAS_H
#define TAS_H

#include <stdlib.h>
#include <stdio.h>

typedef struct heap_node
{
    int idx;        // index dans le graph
    float distance; // distance connue
} heap_node;

typedef struct heap
{
    heap_node *data; // tableau de heap_node
    int capacity;    // capacité totale
    int taille;      // taille du tableau
} heap;

heap *create_heap(int cap);
heap_node extraire_min(heap *h);
void ajouter_un(heap *h, int idx, float dist);
void liberer_heap(heap *h);

int empty_head(heap *h);
#endif