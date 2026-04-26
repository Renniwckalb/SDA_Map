#include "a_star.h"
#include "global_var.h"

#define DEG_TO_M 111320.0f

float *f_dist;

//les fonctions

//fonction de h(n)
//racine carre (carre(xb - xn) + carre(yb-yn))
float h(int id_start , int id_end) {
    float x = (graph[id_end]->x - graph[id_start]->x) * DEG_TO_M;
    float lat_rad = graph[id_start]->y * (M_PI / 180.0f);
    float y = (graph[id_end]->y - graph[id_start]->y) * DEG_TO_M * cosf(lat_rad);
    return sqrtf(x * x + y * y); //sqrtf pour les floats
}

float h_CSR(int id_start , int id_end) {
    float x = (g->nodes[id_end].x - g->nodes[id_start].x) * DEG_TO_M;
    float lat_rad = g->nodes[id_start].y * (M_PI / 180.0f);
    float y = (g->nodes[id_end].y - g->nodes[id_start].y) * DEG_TO_M *  cosf(lat_rad);
    return sqrtf(x * x + y * y); //sqrtf pour les floats
}

//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindist(){
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i =0;i< n;i++){
        if(!visited[i] && f_dist[i] < min){
            minindex = i;
            min = f_dist[i];
        }
    }
    return minindex;
}

//fonction pour mettre à jour les distances des voisins de y
//et les f_dist
void min_enfant(int y,int end_index){
    int taille = graph[y]->nb_relations;
    for (int i =0 ; i< taille; i++){
        int voisin = switch_id (graph[y]->childs[i].end_id);
        if (voisin == -1) continue;
        if(!visited[voisin]) {
            float dist_yi = graph[y]->childs[i].distance;
            if(distances[y]+dist_yi < distances[voisin]){
                distances[voisin] = distances[y]+dist_yi;
                f_dist[voisin] = distances[y]+dist_yi + h(voisin,end_index);
                chemin[voisin] = graph[y]->id;
            }
        }
    }
}

//fonction d'inisialisation de astar (mettre les distances à l'infini  et debut à 0)
void init_astar (long int start_id, int e_id) {
    int  s_id = switch_id(start_id);
    for (int i =0; i< n ; i++){
        distances[i] = INFINITY;
        f_dist[i] = INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_id]=0;
    f_dist[s_id] = h(s_id,e_id);
}

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void astar (long int start_id, long int end_id){
    int e_id = switch_id(end_id);
    init_astar (start_id, e_id);
    for (int i =0; i< n ; i++){
        int m = mindist();
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (m == e_id) break;

        put_visit(m);
        min_enfant(m,e_id);
    }
}

//fonction pour lancer l'algo
//main
void run_astar_algo(long int start,long int end){

    //allocation de memoire
    f_dist = malloc(n * sizeof(float));

    //application de astar
    astar (start ,end );
    int end_index = switch_id(end);

    printf("--- Résultat ASTAR ---\n");
    if (distances[end_index] == (float) INFINITY) {
        printf("Aucun itinéraire trouvé.\n");
    } else {
        printf("Distance totale : %.2f m\n", distances[end_index]);
        printf("Itinéraire : ");
        affichage(end);
        printf("\n");
    }

}
//libérer mémoire
void free_star(){
    free(f_dist);
}

//fonction mindist de CSR
int CSR_mindist(){
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i =0;i< g->nb_nodes;i++){
        if(!visited[i] && f_dist[i] < min){
            minindex = i;
            min = f_dist[i];
        }
    }
    return minindex;
}
//fonction de min_enfant de CSR
void CSR_min_enfant(int y_idx,int end_index){
    // ACCÈS CSR : On récupère le bloc de voisins directement [cite: 33]
    int nb_v = get_nb_voisin(g, g->nodes[y_idx].id);
    CSR_relation* voisins = get_voisin(g, g->nodes[y_idx].id);

    for (int i =0 ; i< nb_v; i++){
        int v_idx = find_node_index(g, voisins[i].end_id);
        if (v_idx == -1) continue;

        if(!visited[v_idx]) {
            float new_dist = distances[y_idx] + voisins[i].distance;
            if(new_dist < distances[v_idx]){
                distances[v_idx] = new_dist;
                f_dist[v_idx] = new_dist + h_CSR(v_idx,end_index);
                chemin[v_idx] = g->nodes[y_idx].id;
            }
        }
    }
}
//fonction init astar pour CSR
void CSR_init_astar (long int start_id, int e_id){
    int s_idx = find_node_index(g, start_id);
    for (int i =0; i< g->nb_nodes ; i++){
        distances[i] =(float) INFINITY;
        f_dist[i] = (float)INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_idx]= 0.0f;
    f_dist[s_idx] = h_CSR(s_idx,e_id);
}
//fonction astar pour CSR
void CSR_astar (long int start_id, long int end_id){
    int end_idx = find_node_index(g, end_id);
    CSR_init_astar(start_id, end_idx);

    for (int i =0; i< g->nb_nodes ; i++){
        int m = CSR_mindist();
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (m == end_idx) break;

        put_visit(m);
        CSR_min_enfant(m,end_idx);
    }
}

//fonction pour lancer l'algo astar CSR
void CSR_run_astar_algo(long int start,long int end){
    //allocation de memoire
    f_dist = malloc(n * sizeof(float));

    //application de astar
    CSR_astar (start ,end );
    int end_idx = find_node_index(g, end);

    printf("--- Résultat CSR ASTAR ---\n");
    if (distances[end_idx] == (float) INFINITY) {
        printf("Aucun itinéraire trouvé.\n");
    } else {
        printf("Distance totale : %.2f m\n", distances[end_idx]);
        printf("Itinéraire : ");
        CSR_affichage(end);
        printf("\n");
    }
}