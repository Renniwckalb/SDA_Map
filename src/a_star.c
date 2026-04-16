#include "a_star.h"

//les fonctions
//une fonction qui donne des enties de 0->n aux id long 0->n
//lid : l'identifiant long  donné dans la structure node
int switch_id (long int lid){
    for (int i=0; i< n; i++){
        if(graph[i]->id == lid){
            return i;
        }
    }
    return -1; //sinon
}

//fonction de h(n)
//racine carre (carre(xb - xn) + carre(yb-yn))
float h(int id_start , int id_end) {
    float x =graph[id_end]->x - graph[id_start]->x ;
    float y = graph[id_end]->y - graph[id_start]->y ;
    return sqrtf(x * x + y * y); //sqrtf pour les floats
}

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x){
    visited [x] = 1;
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
                chemin[voisin] = y;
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

//fonction d'affichage du chemin le plus courts
void affichage(long int end_id){
    int ed = switch_id(end_id);
    if(chemin[ed] == -1){
        printf("%ld", end_id);
        return;
    }
    affichage(chemin[ed]);
    printf("->%ld", end_id);
}
//la fonction main
void main(){
    //les points
    long int start,end;
    //creation du node (ouverture et lecture)
    FILE* fnode  = fopen("noeuds.csv", "r");
    FILE* farret = fopen("aretes.csv", "r");
    //initiation du graphe
    graph =  csv_to_node(fnode, farret);
    n =  number_line(fnode);
    //fermeture
    fclose(fnode);
    fclose(farret);
    //allocation de memoire
    visited   = calloc(n, sizeof(int));
    chemin    = malloc(n * sizeof(int));
    distances = malloc(n * sizeof(float));
    f_dist = malloc(n * sizeof(float));
    //definition manuelle des sommet de debut et d'arriver
    printf("donner votre point de depart:");
    scanf("%ld",&start);
    printf("donner votre point d'arriver:");
    scanf("%ld",&end);
    //application de djikstra
    astar (start ,end );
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
    free(f_dist);
}