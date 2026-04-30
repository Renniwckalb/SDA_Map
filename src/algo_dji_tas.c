#include "algo_dji_tas.h"
#include "global_var.h"
#include "tas.h"
#include <time.h>
// les fonctions

// une fonction qui Elle parcourt tous les sommets
// et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
// si -1 y a plus d'enfant

// fonction pour mettre à jour les distances des voisins de y
void min_enfantdt(int y, heap *h)
{
    int taille = graph[y]->nb_relations;
    for (int i = 0; i < taille; i++)
    {
        int voisin = switch_id(graph[y]->childs[i].end_id);
        if (voisin == -1)
            continue;
        if (!visited[voisin])
        {
            float dist_yi = graph[y]->childs[i].distance;
            if (distances[y] + dist_yi < distances[voisin])
            {
                distances[voisin] = distances[y] + dist_yi;
                chemin[voisin] = graph[y]->id;
                ajouter_un(h, voisin, distances[voisin]);
            }
        }
    }
}

// fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_tas_djikstra(long int start_id, heap *h)
{
    int s_id = switch_id(start_id);
    for (int i = 0; i < n; i++)
    {
        distances[i] = INFINITY;
        chemin[i] = -1;
        visited[i] = 0;
    }
    distances[s_id] = 0;
    ajouter_un(h, s_id, 0.0f);
}

// fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
void tas_djikstra(long int start_id, long int end_id)
{
    heap *h = create_heap(n);
    init_tas_djikstra(start_id, h);
    int end_index = switch_id(end_id);
    while (!empty_head(h))
    {
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (m == end_index)
            break;
        if (visited[m])
            continue;
        if (m == -1 || distances[m] == (float) INFINITY)
            break;
        put_visit(m);
        min_enfantdt(m, h);
    }
    liberer_heap(h);
}

// la fonction main
// fonction pour lancer l'algo
void run_tas_dji_algo(long int start, long int end)
{
    // application de djikstra

    tas_djikstra(start, end);
    int end_index = switch_id(end);
    printf("--- Résultat Tas  Dijkstra ---\n");
    printf("Distance totale : %.2f\n", distances[end_index]);

    // affichage du chemin le plus courts
    printf("Itinéraire : ");
    affichage(end);
    printf("\n");
}

//fonction CSR
//fonction min_enfantdt pour CSR
void CSR_min_enfantdt(int y_idx,heap *h) {
    // ACCÈS CSR : On récupère le bloc de voisins directement [cite: 33]
    int nb_v = get_nb_voisin(g, g->nodes[y_idx].id);
    CSR_relation* voisins = get_voisin(g, g->nodes[y_idx].id);

    for (int i = 0; i < nb_v; i++) {
        // Traduction ID réel -> Index interne via recherche binaire
        int v_idx = find_node_index(g, voisins[i].end_id);
        if (v_idx == -1) continue;

        if (!visited[v_idx]) {
            float new_dist = distances[y_idx] + voisins[i].distance;
            if (new_dist < distances[v_idx]) {
                distances[v_idx] = new_dist;
                chemin[v_idx] = g->nodes[y_idx].id; // On stocke l'ID parent
                ajouter_un(h, v_idx, distances[v_idx]);
            }
        }
    }
}
//fonction init djikstra pour CSR
void CSR_init_tas_djikstra(long int start_id,heap *h) {
    int s_idx = find_node_index(g, start_id);
    for (int i = 0; i < g->nb_nodes; i++) {
        distances[i] = (float) INFINITY;
        visited[i] = 0;
        chemin[i] = -1;
    }
    distances[s_idx] = 0.0f;
    ajouter_un(h, s_idx, 0.0f);
}
//fonction d'implementation de l'algo djikstra pour CSR
void CSR_tas_djikstra(long int start_id, long int end_id) {
    heap *h = create_heap(g->nb_nodes);
    CSR_init_tas_djikstra(start_id,h);
    int end_idx = find_node_index(g, end_id);

    while (!empty_head(h)){
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (m == end_idx) break;      // ← vérifier d'abord
        if (visited[m]) continue;
        if (m == -1 || distances[m] == (float) INFINITY) break;
        
        put_visit(m);
        CSR_min_enfantdt(m, h);
    }
    liberer_heap(h);
}
//fonction pour lancer l'algo pour CSR
void CSR_run_tas_djikstra(long int start, long int end) {
    int end_idx = find_node_index(g, end);
    if (end_idx == -1) return;

    CSR_tas_djikstra(start, end);

    printf("--- Résultat CSR Dijkstra ---\n");
    if (distances[end_idx] == (float) INFINITY) {
        printf("Aucun itinéraire trouvé.\n");
    } else {
        printf("Distance totale : %.2f m\n", distances[end_idx]);
        printf("Itinéraire : ");
        CSR_affichage(end);
        printf("\n");
    }
}