#include "algo_dji.h"
#include "global_var.h"
//les fonctions

//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindistd(){
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i =0;i< n;i++){
        if(!visited[i] && distances[i] < min){
            minindex = i;
            min = distances[i];
        }
    }
    return minindex;
}

//fonction pour mettre à jour les distances des voisins de y
void min_enfantd(int y){
    int taille = graph[y]->nb_relations;
    for (int i =0 ; i< taille; i++){
        int voisin = switch_id (graph[y]->childs[i].end_id);
        if (voisin == -1) continue;
        if(!visited[voisin]) {
            float dist_yi = graph[y]->childs[i].distance;
            if(distances[y]+dist_yi < distances[voisin]){
                distances[voisin] = distances[y]+dist_yi;
                chemin[voisin] = graph[y]->id;
            }
        }
    }
}

//fonction d'inisialisation de Djikstra (mettre les distances à l'infini  et debut à 0)
void init_djikstra (long int start_id) {
    int  s_id =switch_id(start_id);
    for (int i =0; i< n ; i++){
        distances[i] = INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_id]=0;
}

//fonction qui applique l'algorithme djikstra et retourne le chemin le plus courts
void djikstra (long int start_id, long int end_id){
    init_djikstra (start_id);
    int end_index = switch_id(end_id);
    for (int i =0; i< n ; i++){
        int m = mindistd();
        if (distances[m] == (float) INFINITY || m == -1) break;
        //le sommet final est atteint
        if(m == end_index) break;
        //marquer le sommet visité
        put_visit(m);
        //regarder les enfants avec la plus petite distance
        min_enfantd(m);
    }
}

//la fonction main
//fonction pour lancer l'algo
void run_dji_algo(long int start,long int end){
    //application de djikstra
    djikstra (start, end);
    int end_index = switch_id(end);
    printf("--- Résultat  Dijkstra ---\n");
    if (distances[end_index] == (float) INFINITY) {
        printf("Aucun itinéraire trouvé.\n");
    } else {
        printf("Distance totale : %.2f m\n", distances[end_index]);
        printf("Itinéraire : ");
        affichage(end);
        printf("\n");
    }
}

int CSR_mindistd() {
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i = 0; i < g->nb_nodes; i++) {
        if (!visited[i] && distances[i] < min) {
            minindex = i;
            min = distances[i];
        }
    }
    return minindex;
}

void CSR_min_enfantd(int y_idx) {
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
            }
        }
    }
}

void CSR_init_djikstra(long int start_id) {
    int s_idx = find_node_index(g, start_id);
    for (int i = 0; i < g->nb_nodes; i++) {
        distances[i] = (float) INFINITY;
        visited[i] = 0;
        chemin[i] = -1;
    }
    distances[s_idx] = 0.0f;
}

void CSR_djikstra(long int start_id, long int end_id) {
    CSR_init_djikstra(start_id);
    int end_idx = find_node_index(g, end_id);

    for (int i = 0; i < g->nb_nodes; i++) {
        int m = CSR_mindistd();
        if (m == -1 || distances[m] == (float) INFINITY) break;
        
        put_visit(m); // Marquer comme extrait
        if (m == end_idx) break; // Cible atteinte

        CSR_min_enfantd(m);
    }
}

void CSR_run_djikstra(long int start, long int end) {
    int end_idx = find_node_index(g, end);
    if (end_idx == -1) return;

    CSR_djikstra(start, end);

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