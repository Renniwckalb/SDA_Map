#include <stdio.h>
#include <stdlib.h>

#include "CSRnode.h"

//************************************
//*        FONCTION Utilitaire       *
//************************************

int CSR_number_line(FILE* f){
    if (!f) return 0;
    rewind(f);
    int ch, count = 0, last = '\n';
    while((ch = fgetc(f)) != EOF){
        if (ch == '\n') count++;
        last = ch;
    }
    if (last != '\n' && count > 0) count++;
    rewind(f);
    return count;
}

int compare_nodes(const void* a, const void* b){
    long int id_a = ((CSR_node*)a)->id;
    long int id_b = ((CSR_node*)b)->id;
    return (id_a > id_b)-(id_a < id_b);
}

int find_node_index(CSR_graph* g, long int target){
    int low = 0;
    int high = g->nb_nodes-1;
    while(low <= high){
        int mid = low+(high-low) / 2;
        if (g->nodes[mid].id == target) return mid;
        if(g->nodes[mid].id < target){    
            low = mid+1;
        }
        else{
            high = mid-1;
        }
    }
    return -1;
}

//************************************
//*        FONCTION PARSING          *
//************************************

CSR_graph* init_graph(int nb_nodes, int nb_edges){
    CSR_graph* g = malloc(sizeof(CSR_graph));
    if (!g) return NULL;
    g->nb_nodes = nb_nodes;
    g->nb_edges = nb_edges;
    g->nodes = malloc(sizeof(CSR_node) * nb_nodes);
    g->offsets = malloc(sizeof(int) * (nb_nodes + 1));
    g->all_edges = malloc(sizeof(CSR_relation) * nb_edges);
    if (!g->nodes || !g->offsets || !g->all_edges){
        destroy_graph(g);
        return NULL;
    }
    return g;
}

CSR_graph* load_graph(char* name){
    // pnode  : Nom du fichier des noeuds
    // parret : Nom du fichier des arretes
    char pnode[256], parret[256];
    char buff[1024];

    // Variable de pour le parsing des arretes
    // A savoir que le fichier des arretes et toujours construit
    // source_index destination_index distance
    long int src, dest;
    float dist;
    int src_id;

    sprintf(pnode, "./data/noeuds_%s.csv", name);
    sprintf(parret, "./data/aretes_%s.csv", name);
    
    FILE* f_n = fopen(pnode, "r");
    FILE* f_a = fopen(parret, "r");
    if(!f_n || !f_a){
        if (f_n) fclose(f_n);
        if (f_a) fclose(f_a);
        return NULL;
    }

    // -1 pour retirer le header du fichier csv
    int n_nodes = CSR_number_line(f_n)-1;
    int n_edges = CSR_number_line(f_a)-1;
    CSR_graph* g = init_graph(n_nodes, n_edges);
    
    // Chargement de l'ensemble des noeuds
    fgets(buff, sizeof(buff), f_n); // Skip header
    for(int i = 0; i < n_nodes; i++){
        fgets(buff, sizeof(buff), f_n);
        sscanf(buff, "%ld,%f,%f", &g->nodes[i].id, &g->nodes[i].y, &g->nodes[i].x); //Remplis la node
    }
    
    // Tri les noeuds par ID, pour permettre une recherche binaire
    qsort(g->nodes, g->nb_nodes, sizeof(CSR_node), compare_nodes);
    int* tmp_count = calloc(n_nodes, sizeof(int));
    if (!tmp_count) {
        destroy_graph(g);
        fclose(f_n);
        fclose(f_a);
        return NULL;
    }


    // Premier lecture du fichier pour compter nombre voisins
    fgets(buff, sizeof(buff), f_a);
    while(fgets(buff, sizeof(buff), f_a)){
        sscanf(buff, "%ld,%ld,%f", &src, &dest, &dist);

        src_id = find_node_index(g, src);
        if (src_id != -1) tmp_count[src_id]++;
    }

    // Calcul des offsets à partir des nb_relations
    int cumulative = 0;
    for(int i = 0; i < n_nodes; i++){
        g->offsets[i] = cumulative;
        cumulative += tmp_count[i];
    }
    g->offsets[n_nodes] = cumulative;

    for(int i = 0; i < n_nodes; i++){
        tmp_count[i] = g->offsets[i];
    }

    // Second lecture du fichier pour le stockage dans all_edges
    rewind(f_a);
    fgets(buff, sizeof(buff), f_a); // Skip header

    while(fgets(buff, sizeof(buff), f_a)){
        sscanf(buff, "%ld,%ld,%f", &src, &dest, &dist);
        src_id = find_node_index(g, src);
        if (src_id != -1){
            int write_idx = tmp_count[src_id];
            g->all_edges[write_idx].end_id = dest;
            g->all_edges[write_idx].distance = dist;
            tmp_count[src_id]++;
        }
    }
    free(tmp_count);
    fclose(f_a);
    fclose(f_n);
    return g;
}

void destroy_graph(CSR_graph* g){
    if (!g) return;
    free(g->nodes);
    free(g->offsets);
    free(g->all_edges);
    free(g);
}


//************************************
//* FONCTION Utilitaire Utilisateur  *
//************************************


int get_nb_voisin(CSR_graph* g, long int node){
    int node_id = find_node_index(g, node);
    if(node_id != -1){
        return g->offsets[node_id + 1] - g->offsets[node_id];
    }
    return -1;
}

CSR_relation* get_voisin(CSR_graph* g, long int node){
    int node_id = find_node_index(g, node);
    
    if(node_id != -1){
        return &(g->all_edges[g->offsets[node_id]]);
    }
    return NULL;
}

void afficher_graph(CSR_graph* g){
    if(g == NULL){
        printf("Erreur : Graphe inexistant.\n");
        return;
    }

    printf("=== AFFICHAGE DU GRAPHE (%d noeuds, %d aretes) ===\n", g->nb_nodes, g->nb_edges);

    for (int i = 0; i < g->nb_nodes; i++){
        printf("Noeud [%d] (ID: %ld) | x: %.2f, y: %.2f\n", 
                i, g->nodes[i].id, g->nodes[i].y, g->nodes[i].x);

        int nb = get_nb_voisin(g, g->nodes[i].id);
        if(nb <= 0){
            printf("  -> Aucun voisin\n");
        }
        else{
            //Exemple pour recuperer les autres voisins
            CSR_relation* voisin = get_voisin(g, g->nodes[i].id);
            for(int j = 0; j<nb; j++){
                printf("  -> Voisin: ID %ld | Distance: %.2f\n",
                        voisin[j].end_id, 
                        voisin[j].distance);
            }
        }
        printf("--------------------------------------------------\n");
    }
}
