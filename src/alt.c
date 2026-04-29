#include "alt.h"
#include "algo_dji.h"
#include "global_var.h"
float *fl_dist;

//les landmarks (point dans le graph)
//west : x min , east : x max
//sud : y min , nord : y max
long int west , east;
long int sud, nord;
//une matrice qui stocke la distance entre les landmarks et les id du graph
//0: west, 1:sud, 2:east et 3:nord
float **landmark;

//fonction pour retrouver le min/max des  x et y
void max_min(){
    //min
    float x_min = graph[0]->x;
    float y_min = graph[0]->y;
    //max
    float x_max = graph[0]->x;
    float y_max = graph[0]->y;
    //landmarks
    west= east= sud = nord = graph[0]->id;
    
    for(int i = 1; i<n;i++){
        if (graph[i] == NULL) {
            //printf("graph[%d] est NULL\n", i);
            break;
        }
        if(x_min > graph[i]->x){
            x_min = graph[i]->x;
            west = graph[i]->id;
        }
        if(y_min > graph[i]->y){
            y_min = graph[i]->y;
            sud = graph[i]->id;
        }
        if(x_max < graph[i]->x){
            x_max = graph[i]->x;
            east = graph[i]->id;
        }
        if(y_max < graph[i]->y){
            y_max = graph[i]->y;
            nord = graph[i]->id;
        }
    }
    printf("west=%ld east=%ld sud=%ld nord=%ld\n",west, east, sud, nord);
}

//fonction de calcule et stockage de la distance entre point i et les landmarks
void fill_landmark(long int lid, int l){
    init_djikstra (lid);
    for (int i =0; i< n ; i++){
        int m = mindistd();
        if (distances[m] == (float) INFINITY || m == -1) break;

        //marquer le sommet visité
        put_visit(m);
        //regarder les enfants avec la plus petite distance
        min_enfantd(m);
    }
    for (int j =0; j< n ; j++){
        landmark[l][j] = distances[j];
    }
}
//fonction d'application de fill_landmark sur nos landmark
void dist_lmark(){
    fill_landmark(east, 0);
    fill_landmark(sud,  1);
    fill_landmark(west, 2);
    fill_landmark(nord, 3);
}

void CSR_fill_landmark(long int lid, int l) {
    CSR_init_djikstra(lid);
    for (int i = 0; i < g->nb_nodes; i++) {
        int m = CSR_mindistd();
        if (m == -1 || distances[m] == (float)INFINITY) break;
        put_visit(m);
        CSR_min_enfantd(m);
    }
    for (int j = 0; j < g->nb_nodes; j++) {
        landmark[l][j] = distances[j];
    }
}

void CSR_dist_lmark() {
    // Trouver les landmarks sur g->nodes
    int west_idx=0, east_idx=0, sud_idx=0, nord_idx=0;
    for (int i = 1; i < g->nb_nodes; i++) {
        if (g->nodes[i].x < g->nodes[west_idx].x) west_idx = i;
        if (g->nodes[i].x > g->nodes[east_idx].x) east_idx = i;
        if (g->nodes[i].y < g->nodes[sud_idx].y)  sud_idx  = i;
        if (g->nodes[i].y > g->nodes[nord_idx].y) nord_idx = i;
    }
    CSR_fill_landmark(g->nodes[east_idx].id, 0);
    reset_var();
    CSR_fill_landmark(g->nodes[sud_idx].id,  1);
    reset_var();
    CSR_fill_landmark(g->nodes[west_idx].id, 2);
    reset_var();
    CSR_fill_landmark(g->nodes[nord_idx].id, 3);
    reset_var();
}

//fonction de h(n)
//h(v,t)=max |d(l,t) − d(l,v)|; l∈L
//v: sommet courant
//t : sommet d'arrivé
//l : landmark

float h_alt(int v, int t) {
    float max = 0.0f;
    for (int l = 0; l < 4; l++) {
        // d(l,t) - d(l,v) : si le landmark est "derriere" v, borne inferieure sur dist(v,t)
        float m1 = landmark[l][t] - landmark[l][v];
        // d(l,v) - d(l,t) : symetrique
        float m2 = landmark[l][v] - landmark[l][t];

        if (m1 > max) max = m1;
        if (m2 > max) max = m2;
    }
    return max;

}


//une fonction qui Elle parcourt tous les sommets
//et retourne l'indice du sommet non visité avec la plus petite distance connue depuis le départ.
//si -1 y a plus d'enfant
int mindista(){
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i =0;i< n;i++){
        if(!visited[i] && fl_dist[i] < min){
            minindex = i;
            min = fl_dist[i];
        }
    }
    return minindex;
}

//fonction pour mettre à jour les distances des voisins de y
//et les fl_dist
void min_enfanta(int y,int end_index){
    int taille = graph[y]->nb_relations;
    for (int i =0 ; i< taille; i++){
        int voisin = switch_id (graph[y]->childs[i].end_id);
        if (voisin == -1) continue;
        if(!visited[voisin]) {
            float dist_yi = graph[y]->childs[i].distance;
            if(distances[y]+dist_yi < distances[voisin]){
                distances[voisin] = distances[y]+dist_yi;
                fl_dist[voisin] = distances[y]+dist_yi + h_alt(voisin,end_index);
                chemin[voisin] = graph[y]->id;
            }
        }
    }
}

//fonction d'inisialisation de astar (mettre les distances à l'infini  et debut à 0)
void init_alt (long int start_id, int e_id) {
    int  s_id = switch_id(start_id);
    for (int i =0; i< n ; i++){
        distances[i] = INFINITY;
        fl_dist[i] = INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_id]=0;
    fl_dist[s_id] = h_alt(s_id,e_id);
}

//fonction qui applique l'algorithme astar et retourne le chemin le plus courts
void alt (long int start_id, long int end_id){
    int e_id = switch_id(end_id);
    init_alt (start_id, e_id);
    for (int i =0; i< n ; i++){
        int m = mindista();
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (m == e_id) break;

        put_visit(m);
        min_enfanta(m,e_id);
    }
}
//fonction d'inisialisation de pretretement
void run_pre(){
    landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        landmark[i] = malloc(n * sizeof(float));
    }
    //application de alt
    max_min();
    dist_lmark();
}
//la fonction main
//fonction pour lancer l'algo
void run_alt_algo(long int start,long int end){
    //allocation de memoire
    fl_dist = malloc(n * sizeof(float));
    alt (start ,end );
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
void free_fl(){
    free(fl_dist);
    fl_dist = NULL;
}
void free_alt(){
    if (landmark != NULL) {
        for (int i = 0; i < 4; i++) {
            if (landmark[i] != NULL) free(landmark[i]);
        }
        free(landmark);
        landmark = NULL;
    }
}

//CSR fonctions
//fonction mindista de CSR
int CSR_mindista(){
    int minindex = -1;
    float min = (float) INFINITY;
    for (int i =0;i< g->nb_nodes;i++){
        if(!visited[i] && fl_dist[i] < min){
            minindex = i;
            min = fl_dist[i];
        }
    }
    return minindex;
}
//fonction de min_enfanta de CSR
void CSR_min_enfanta(int y_idx,int end_index){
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
                fl_dist[v_idx] = new_dist + h_alt(v_idx,end_index);
                chemin[v_idx] = g->nodes[y_idx].id;
            }
        }
    }
}

void CSR_init_alt (long int start_id, int e_id){
    int s_idx = find_node_index(g, start_id); 
    for (int i =0; i< g->nb_nodes ; i++){
        distances[i] = (float)INFINITY;
        fl_dist[i] = (float)INFINITY;
        chemin[i]=-1;
        visited[i]=0;
    }
    distances[s_idx]=0.0f;
    fl_dist[s_idx] = h_alt(s_idx,e_id);
}
//fonction alt pour CSR
void CSR_alt (long int start_id, long int end_id){
    int end_idx = find_node_index(g, end_id);
    CSR_init_alt (start_id, end_idx);
    for (int i =0; i< g->nb_nodes ; i++){
        int m = CSR_mindista();
        if (distances[m] == (float) INFINITY || m == -1) break;
        if (m == end_idx) break;

        put_visit(m);
        CSR_min_enfanta(m,end_idx);
    }
}
//fonction d'inisialisation de pretretement pour CSR
void CSR_run_pre(){
    landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        landmark[i] = malloc(g->nb_nodes * sizeof(float));
    }
    //application de alt
    CSR_dist_lmark();
}
//fonction pour lancer l'algo astar alt CSR
void CSR_run_alt_algo(long int start,long int end){
    //allocation de memoire
    fl_dist = malloc(g->nb_nodes * sizeof(float));
    CSR_alt(start ,end );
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