#include "alt.h"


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

//fonction de h(n)
//h(v,t)=max |d(l,t) − d(l,v)|; l∈L
//v: sommet courant
//t : sommet d'arrivé
//l : landmark
float h_alt(int v , int t) {
    float max =0;
    for (int l = 0; l < 4; l++)
    {
        float m = fabsf(landmark[l][t] - landmark[l][v]);
        if(m > max) max = m;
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

//la fonction main
//fonction pour lancer l'algo
/*void run_alt_algo(long int start,long int end){

    //allocation de memoire
    visited   = calloc(n, sizeof(int));
    chemin    = malloc(n * sizeof(long int));
    distances = malloc(n * sizeof(float));
    fl_dist = malloc(n * sizeof(float));
    landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        landmark[i] = malloc(n * sizeof(float));
    }

    //application de alt
    max_min();
    dist_lmark();

    alt (start ,end );
    int end_index = switch_id(end);
    printf("Distance totale : %.2f\n", distances[end_index]);

    //affichage du chemin le plus courts
    printf("Itinéraire : ");
    affichage(end);
    printf("\n");

     //libérer mémoire
    free(visited);
    free(chemin);
    free(distances);
    free(fl_dist);
    for (int i = 0; i < 4; i++){
        free(landmark[i]);
    }
    free(landmark);
}*/
int main()
{
    // les points
    long int start, end;
    // creation du node (ouverture et lecture)
    FILE *fnode = fopen("../data/noeuds_villetaneuse.csv", "r");
    FILE *farret = fopen("../data/aretes_villetaneuse.csv", "r");
    n = number_line(fnode);
    rewind(fnode);
    // initiation du graphe
    graph = csv_to_node(fnode, farret);
    // fermeture
    fclose(fnode);
    fclose(farret);
    // allocation de memoire
    visited = calloc(n, sizeof(int));
    chemin = malloc(n * sizeof(long int));
    distances = malloc(n * sizeof(float));
    fl_dist = malloc(n * sizeof(float));
    landmark = malloc(4 * sizeof(float*));
    for (int i = 0; i < 4; i++){
        landmark[i] = malloc(n * sizeof(float));
    }
    
    // definition manuelle des sommet de debut et d'arriver
    printf("donner votre point de depart:");
    scanf("%ld", &start);
    printf("donner votre point d'arriver:");
    scanf("%ld", &end);
    // application de alt
    max_min();
    dist_lmark();
    alt(start, end);
    int end_index = switch_id(end);
    printf("Distance totale : %.2f\n", distances[end_index]);
    // affichage du chemin le plus courts
    printf("Itinéraire : ");
    affichage(end);
    printf("\n");
    // libérer mémoire
    free(visited);
    free(chemin);
    free(distances);
    free(fl_dist);
    for (int i = 0; i < 4; i++){
        free(landmark[i]);
    }
    free(landmark);
    return 0;
}
//347347011
//347347257