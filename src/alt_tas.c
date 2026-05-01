#include "alt_tas.h"
#include "global_var.h"
#include "algo_dji_tas.h"
#include "tas.h"
float *tas_fl_dist;

//les landmarks (point dans le graph)
//tas_west : x min , tas_east : x max
//tas_sud : y min , tas_nord : y max
long int tas_west , tas_east;
long int tas_sud, tas_nord;
//une matrice qui stocke la distance entre les landmarks et les id du graph
//0: tas_west, 1:tas_sud, 2:tas_east et 3:tas_nord
float **tas_landmark;

//fonction pour retrouver le min/max des  x et y
void tas_max_min(){
    //min
    float x_min = graph[0]->x;
    float y_min = graph[0]->y;
    //max
    float x_max = graph[0]->x;
    float y_max = graph[0]->y;
    //landmarks
    tas_west= tas_east= tas_sud = tas_nord = graph[0]->id;
    
    for(int i = 1; i<n;i++){
        if (graph[i] == NULL) {
            //printf("graph[%d] est NULL\n", i);
            break;
        }
        if(x_min > graph[i]->x){
            x_min = graph[i]->x;
            tas_west = graph[i]->id;
        }
        if(y_min > graph[i]->y){
            y_min = graph[i]->y;
            tas_sud = graph[i]->id;
        }
        if(x_max < graph[i]->x){
            x_max = graph[i]->x;
            tas_east = graph[i]->id;
        }
        if(y_max < graph[i]->y){
            y_max = graph[i]->y;
            tas_nord = graph[i]->id;
        }
    }
    printf("tas_west=%ld tas_east=%ld tas_sud=%ld tas_nord=%ld\n",tas_west, tas_east, tas_sud, tas_nord);
}

//fonction de calcule et stockage de la distance entre point i et les landmarks
void tas_fill_landmark(long int lid,int l){
    heap *h = create_heap(n);
    int s_id = switch_id(lid);
    for(int i = 0; i < n; i++){
        distances[i] = INFINITY;
        visited[i] = 0;
    }
    distances[s_id] = 0.0f;
    ajouter_un(h, s_id, 0.0f);

    while (!empty_head(h)) {
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (visited[m]) continue;
        if (distances[m] == (float)INFINITY) break;
        put_visit(m);
        min_enfantdt(m, h);
    }
    liberer_heap(h);

    for (int j =0; j< n ; j++){
        tas_landmark[l][j] = distances[j];
    }
}
//fonction d'application de fill_landmark sur nos tas_landmark
void tas_dist_lmark(){
    tas_fill_landmark(tas_east, 0);
    reset_var();
    tas_fill_landmark(tas_sud,  1);
    reset_var();
    tas_fill_landmark(tas_west, 2);
    reset_var();
    tas_fill_landmark(tas_nord, 3);
}

void CSR_tas_fill_landmark(long int lid,int l) {
    heap *h = create_heap(g->nb_nodes);
    int s_idx = find_node_index(g, lid);
    for(int i = 0; i < g->nb_nodes; i++){
        distances[i] = INFINITY;
        visited[i] = 0;
    }
    distances[s_idx] = 0.0f;
    ajouter_un(h, s_idx, 0.0f);

    while (!empty_head(h)) {
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (visited[m]) continue;
        if (distances[m] == (float)INFINITY) break;
        put_visit(m);
        CSR_min_enfantdt(m, h);
    }
    liberer_heap(h);

    for (int j = 0; j < g->nb_nodes; j++) {
        tas_landmark[l][j] = distances[j];
    }
}

void CSR_tas_dist_lmark() {
    // Trouver les landmarks sur g->nodes
    int west_idx=0, east_idx=0, sud_idx=0, nord_idx=0;
    for (int i = 1; i < g->nb_nodes; i++) {
        if (g->nodes[i].x < g->nodes[west_idx].x) west_idx = i;
        if (g->nodes[i].x > g->nodes[east_idx].x) east_idx = i;
        if (g->nodes[i].y < g->nodes[sud_idx].y)  sud_idx  = i;
        if (g->nodes[i].y > g->nodes[nord_idx].y) nord_idx = i;
    }
    CSR_tas_fill_landmark(g->nodes[east_idx].id, 0);
    reset_var();
    CSR_tas_fill_landmark(g->nodes[sud_idx].id,  1);
    reset_var();
    CSR_tas_fill_landmark(g->nodes[west_idx].id, 2);
    reset_var();
    CSR_tas_fill_landmark(g->nodes[nord_idx].id, 3);
    reset_var();
}

//fonction de h(n)
//h(v,t)=max |d(l,t) − d(l,v)|; l∈L
//v: sommet courant
//t : sommet d'arrivé
//l : tas_landmark
float tas_h_alt(int v , int t) {
    float max = 0.0f;
    for (int l = 0; l < 4; l++) {
        // d(l,t) - d(l,v) : si le tas_landmark est "derriere" v, borne inferieure sur dist(v,t)
        float m1 = tas_landmark[l][t] - tas_landmark[l][v];
        // d(l,v) - d(l,t) : symetrique
        float m2 = tas_landmark[l][v] - tas_landmark[l][t];

        if (m1 > max) max = m1;
        if (m2 > max) max = m2;
    }
    return max;
}

//fonction pour mettre à jour les distances des voisins de y
//et les tas_fl_dist
void min_enfantat(int y,int end_index,heap *h){
    int taille = graph[y]->nb_relations;
    for (int i =0 ; i< taille; i++){
        int voisin = switch_id (graph[y]->childs[i].end_id);
        if (voisin == -1) continue;
        if(!visited[voisin]) {
            float dist_yi = graph[y]->childs[i].distance;
            if(distances[y]+dist_yi < distances[voisin]){
                distances[voisin] = distances[y]+dist_yi;
                tas_fl_dist[voisin] = distances[y]+dist_yi + tas_h_alt(voisin,end_index);
                chemin[voisin] = graph[y]->id;
                ajouter_un(h, voisin, tas_fl_dist[voisin]);
            }
        }
    }
}

//fonction d'inisialisation de astar (mettre les distances à l'infini  et debut à 0)
void init_tas_alt (long int start_id, int e_id,heap *h) {
    int  s_id = switch_id(start_id);
    for (int i =0; i< n ; i++){
        distances[i] = INFINITY;
        tas_fl_dist[i] = INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_id]=0.0f;
    tas_fl_dist[s_id] = tas_h_alt(s_id,e_id);
    ajouter_un(h, s_id, tas_fl_dist[s_id]);
}

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void tas_alt (long int start_id, long int end_id){
    heap *h = create_heap(n);
    int e_id = switch_id(end_id);
    init_tas_alt (start_id, e_id,h);
    while (!empty_head(h)){
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (visited[m]) continue;
        if (m == e_id) break;

        put_visit(m);
        min_enfantat(m,e_id,h);
    }
    liberer_heap(h);
}
//fonction d'inisialisation de pretraitement
void run_tas_pre(){
    tas_landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        tas_landmark[i] = malloc(n * sizeof(float));
    }
    //application de alt
    tas_max_min();
    tas_dist_lmark();
}
//la fonction main
//fonction pour lancer l'algo
void run_tas_alt_algo(long int start,long int end){
    //allocation de memoire
    tas_fl_dist = malloc(n * sizeof(float));
    tas_alt (start ,end );
    int end_index = switch_id(end);
    printf("--- Résultat ASTAR ALT ---\n");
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
void free_tas_fl(){
    free(tas_fl_dist);
    tas_fl_dist = NULL;
}
void free_tas_alt(){
    for (int i = 0; i < 4; i++){
        free(tas_landmark[i]);
    }
    free(tas_landmark);
}
//CSR fonctions

//fonction de min_enfanta de CSR
void CSR_min_enfantat(int y_idx,int end_index,heap *h){
    // ACCÈS CSR : On récupère le bloc de voisins directement [cite: 33]
    int nb_v = get_nb_voisin(g, g->nodes[y_idx].id);
    CSR_relation* voisins = get_voisin(g, g->nodes[y_idx].id);

    for (int i =0 ; i< nb_v; i++){
        int v_idx = find_node_index(g, voisins[i].end_id);
        if (v_idx == -1) continue;

        if(!visited[v_idx]) {
            float new_dist = voisins[i].distance + distances[y_idx];
            if(new_dist < distances[v_idx]){
                distances[v_idx] = new_dist;
                tas_fl_dist[v_idx] = new_dist + tas_h_alt(v_idx,end_index);
                chemin[v_idx] = g->nodes[y_idx].id;
                ajouter_un(h, v_idx, tas_fl_dist[v_idx]);
            }
        }
    }
}

void CSR_init_tas_alt (long int start_id, int e_id,heap *h){
    int s_idx = find_node_index(g, start_id);
    for (int i =0; i< g->nb_nodes ; i++){
        distances[i] = (float)INFINITY;
        tas_fl_dist[i] = (float)INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_idx]=0.0f;
    tas_fl_dist[s_idx] = tas_h_alt(s_idx,e_id);
    ajouter_un(h, s_idx, tas_fl_dist[s_idx]);
}
//fonction alt pour CSR
void CSR_tas_alt (long int start_id, long int end_id){
    heap *h = create_heap(g->nb_nodes);
    int end_idx = find_node_index(g, end_id);
    CSR_init_tas_alt (start_id, end_idx,h);
    while (!empty_head(h)){
        heap_node cur = extraire_min(h);
        int m = cur.idx;
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (visited[m]) continue;
        if (m == end_idx) break;

        put_visit(m);
        CSR_min_enfantat(m,end_idx,h);
    }
    liberer_heap(h);
}
//fonction d'inisialisation de pretraitement pour CSR
void CSR_run_tas_pre(){
    tas_landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        tas_landmark[i] = malloc(g->nb_nodes * sizeof(float));
    }
    //application de alt
    CSR_tas_dist_lmark();
}
//fonction pour lancer l'algo astar alt CSR
void CSR_run_tas_alt_algo(long int start,long int end){
     //allocation de memoire
    tas_fl_dist = malloc(g->nb_nodes * sizeof(float));
    CSR_tas_alt(start ,end);
    int end_idx = find_node_index(g, end);
    printf("--- Résultat CSR ASTAR ALT ---\n");
    if (distances[end_idx] == (float) INFINITY) {
        printf("Aucun itinéraire trouvé.\n");
    } else {
        printf("Distance totale : %.2f m\n", distances[end_idx]);
        printf("Itinéraire : ");
        CSR_affichage(end);
        printf("\n");
    }
}