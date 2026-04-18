#include <stdio.h>
#include <stdlib.h>
#include "node.h"

node** create_table(node** data, int size){
    size_t* res = malloc(sizeof(size_t) + sizeof(node*) * size);
    if (!res){
        perror("Malloc a echoue");
        return NULL;
    }

    *res = (size_t)size;
    node** tab_dest = (node**)(res + 1);

    for(int i = 0; i < size; i++){
        tab_dest[i] = data[i];
    }

    free(data);

    return (node**)(res+1);
}

size_t getsize(node** tab){
    return ((size_t*)tab)[-1];
}

void afficher_tab(node** tab){
    size_t size = getsize(tab);
    for(size_t y = 0; y<size;y++){
        if (tab[y] != NULL){
            afficher_noeud(tab[y]);
        }
    }
}

void destroy_tab(node** tab){
    size_t size = getsize(tab);
    if(tab){
        for (size_t y = 0; y<size; y++){
            if (tab[y] != NULL){
                destroy_node(&tab[y]);
            }
        }
        free(((size_t*)tab)-1);
    }
}