#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"

node *init_node(){
    node *newNode = malloc(sizeof(node));
    if (newNode != NULL){
        newNode->childs = NULL;
        newNode->nb_relations = 0;
    }
    return newNode;
}

void destroy_node(node** noeud){
    if (noeud != NULL && *noeud != NULL){
        if ((*noeud)->childs != NULL){
            free((*noeud)->childs);
        }
        free(*noeud); // On libère la structure, pas l'adresse du pointeur
        *noeud = NULL;
    }
}

relation* search_child(long int target_id, FILE* f, int* count){
    char buff[248];
    relation* tab = NULL;
    *count = 0;

    if (!f) return NULL;

    rewind(f);

    while (fgets(buff, 248, f)){
        buff[strcspn(buff, "\n")] = 0;

        char *token = strtok(buff, ",");
        if (!token) continue;
        
        long int id1 = atol(token);

        if (id1 == target_id){
            char *token_id2 = strtok(NULL, ",");
            char *token_dist = strtok(NULL, ",");

            if (token_id2 && token_dist){
                (*count)++;
                tab = realloc(tab, sizeof(relation) * (*count));
                
                tab[*count - 1].end_id = atol(token_id2);
                tab[*count - 1].distance = atof(token_dist);
            }
        }
    }
    return tab;
}

node* create_node (char* line, FILE* f){
    node* noeud = init_node();
    if (!noeud) return NULL;

    line[strcspn(line, "\n")] = 0;
    char *token = strtok(line, ",");
    if (token){
        noeud->id = atol(token); // <--- TRÈS IMPORTANT : Assigne l'ID au noeud
    }
    
    char *token_x = strtok(NULL, ",");
    char *token_y = strtok(NULL, ",");
    if (token_x && token_y){
        noeud->x = atof(token_x);
        noeud->y = atof(token_y);
    }
    noeud->childs = search_child(noeud->id, f, &noeud->nb_relations);
    return noeud;
}

void afficher_noeud(node* n){
    if (n == NULL){
        printf("Erreur : Afficher un noeud NULL.\n");
        return;
    }
    printf("==========================================\n");
    printf("Node id : %ld\n", n->id);
    printf("Position : x = %f, y = %f\n", n->x, n->y);
    printf("Relations (%d fils) :\n", n->nb_relations);

    if (n->nb_relations == 0 || n->childs == NULL){
        printf("  (Aucune relation)\n");
    } else {
        for (int i = 0; i < n->nb_relations; i++){
            printf("  -> End id: %12ld | Distance: %5.2f\n", 
                    n->childs[i].end_id, 
                    n->childs[i].distance);
        }
    }
    printf("==========================================\n");
}

int number_line(FILE* f){
    if (!f) return 0;
    rewind(f);
    char ch;
    int count = 0;
    
    while ((ch = fgetc(f)) != EOF){
        if (ch == '\n') count++;
    }
    rewind(f);
    return count;
}

node** csv_to_node(FILE* fnode, FILE* farret){
    if(!fnode || !farret) return NULL;

    int n = number_line(fnode);
    node** res = malloc(sizeof(node*) * n);
    if (!res) return NULL;

    char buff[256];
    int i = 0;

    rewind(fnode);
    if(!fgets(buff, sizeof(buff), fnode)){
        free(res);
        return NULL;
    }
    
    while(fgets(buff, sizeof(buff), fnode)){
        res[i] = create_node(buff, farret);
        i++;
    }
    return res;
}

int main(){
    FILE* farret = fopen("./data/aretes_villetaneuse.csv", "r");
    FILE* fnode = fopen("./data/noeuds_villetaneuse.csv", "r");

    if (!farret || !fnode){
        perror("Erreur ouverture fichiers");
        return 1;
    }

    int nb_nodes = number_line(fnode) - 1;
    node** tab = csv_to_node(fnode, farret);

    if (tab){
        afficher_noeud(tab[0]);
        for (int y = 0; y < nb_nodes; y++){
            if (tab[y] != NULL){
                afficher_noeud(tab[y]);
                destroy_node(&tab[y]);
            }
        }
        free(tab);
    }

    fclose(fnode);
    fclose(farret);
    return 0;
}