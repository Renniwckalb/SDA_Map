#include "global_var.h"
#include "node.h"
#include "CSRnode.h"
#include "tab.h"
//graph: structure jsp comment expliquer autrement;
node** graph = NULL;

//Graphe principal en CSR 
CSR_graph* g = NULL;

// tableau pour stocker les sommets visité des neouds l'indice represente le id du node
//0 : non visité / 1: visité
int *visited = NULL;
//tableau du chemin
long int *chemin = NULL;
//distance du chemin parcourus
float *distances = NULL; // pile au lieu
//int taille du noeud
int n = 0;

// Variable globaux pour la recap

int nb_algo = 1;
int last = 0;
algo_time* timer_stack = NULL;

// Tableau deux dimension pour paire de clé
long int** key_tab = NULL;

//************************************
//*  Fonction pour Struccure base    *
//************************************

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

//une fonction pour marquer le sommet visité
// visited = 0 x n'est pas visité
//visited =  1 x est visité
void put_visit(int x){
    visited [x] = 1;
}

//fonction d'affichage du chemin le plus courts
void affichage(long int end_id){
    int ed = switch_id(end_id);
    if(ed == -1) return;
    if(chemin[ed] == -1){
        printf("%ld", end_id);
        return;
    }
    affichage(chemin[ed]);
    printf("->%ld", end_id);
}

//fonction d'initialisation
void run_global_var(char* name){

    char pnode[256], parret[256];
    sprintf(pnode, "./data/noeuds_%s.csv", name);
    sprintf(parret, "./data/aretes_%s.csv", name);

    // creation du node (ouverture et lecture)
    FILE *fnode = fopen(pnode, "r");
    FILE *farret = fopen(parret, "r");

    if (!fnode || !farret) {
        printf("ERREUR fichiers\n");
        return;
    }

    n = number_lines(fnode)-1;
    printf("n = %d\n", n);
    rewind(fnode);
    // initiation du graphe
    graph = csv_to_node(fnode, farret);
    // fermeture
    fclose(fnode);
    fclose(farret);

    //allocation de memoire
    init_global_var();
}

void init_global_var(){
    if(visited) free(visited);
    if(chemin) free(chemin);
    if(distances) free(distances);

    visited = calloc(n, sizeof(int));
    chemin = malloc(sizeof(long int) * n);
    distances = malloc(sizeof(float) * n);

    for(int i=0; i<n; i++) {
        chemin[i] = -1;
        distances[i] = INFINITY;
    }
}

//libérer mémoire
void free_var(){
    // Libérer chaque node du graphe de base
    if(graph){
        for(int i = 0; i < n; i++){
            if(graph[i]) destroy_node(&graph[i]);
        }
        free(graph);
        graph = NULL;
    }
    // Libérer le graphe CSR seulement s'il existe
    if(g){
        destroy_graph(g);
        g = NULL;
    }
    free_global_var();
}

void free_global_var(){
    if(visited){
        free(visited);
        visited = NULL;
    }
    if(chemin){
        free(chemin);
        chemin = NULL;
    }
    if(distances){
        free(distances);
        distances = NULL;
    }
}

int nb_visited(){
    int res = 0;
    for(int i = 0; i<n; i++){
        if(visited[i] == 1){
            res++;
        }
    }
    return res;
}

void reset_var(){
    free_global_var();
    init_global_var();
}

//************************************
//*        Fonction pour CSR         *
//************************************

// Utilitaires de gestion mémoire pour ces variables
void init_CSR_var(char* name){
    g = load_graph(name);
    n = g->nb_nodes;
    init_global_var();
}

void CSR_affichage(long int end_id){
    int ed = find_node_index(g, end_id);
    if(ed == -1) return;
    if(chemin[ed] == -1){
        printf("%ld", end_id);
        return;
    }
    CSR_affichage(chemin[ed]);
    printf("->%ld", end_id);
}

//************************************
//*      Fonction pour Recap         *
//************************************

void init_timer(algo_time* t, char* name, unsigned long time, long int start_id, long int end_id, int visited){
    t->name = malloc(sizeof(char) * (strlen(name)+1));
    if(t->name != NULL){
        strcpy(t->name, name);
    }
    t->time = time;
    t->start_id = start_id;
    t->end_id = end_id;
    t->visited = visited;
}

void free_timer(algo_time* t){
    if(t->name != NULL){
        free(t->name);
        t->name = NULL;
    }
}

void init_timer_stack(){
    last = 0;
    nb_algo = 100;
    timer_stack = malloc(nb_algo * sizeof(algo_time));
}

void add_timer(char* name, clock_t start, clock_t end, long int start_id, long int end_id, int visited){
    if(last == nb_algo){
        nb_algo += 1;
        algo_time* tmp = realloc(timer_stack, nb_algo * sizeof(algo_time));
        if(tmp == NULL){
            for(int i = 0; i<last; i++) free_timer(&timer_stack[i]);
            free(timer_stack);
            return;
        }
        timer_stack = tmp;
        tmp = NULL;
    }
    unsigned long time = ((double)(end - start));
    init_timer(&timer_stack[last], name, time, start_id, end_id, visited);
    last += 1;
}

void free_timer_stack(){
    for(int i=0; i<last; i++) free_timer(&timer_stack[i]);
    free(timer_stack);
    timer_stack = NULL;
}

void afficher_timer(){
    printf("\n%-25s | %-15s | %-15s | %-15s\n", "Nom d'algo", "Temps", "Depart", "Arriver");
    
    for(int i=0; i<90; i++){
        printf("=");
    }
    printf("\n");

    for (int i=0; i<last; i++) {
        // %-20s : chaîne sur 20 caractères, alignée à gauche
        // %-10lu : entier sur 10 caractères, aligné à gauche
        printf("%-25s | %-15lu | %-15ld | %-15ld | %-5d\n", 
            timer_stack[i].name, 
            timer_stack[i].time, 
            timer_stack[i].start_id, 
            timer_stack[i].end_id,
            timer_stack[i].visited
        );
    }
    
    for(int i=0; i<90; i++){
        printf("=");
    }
    printf("\n");
}

void export_timer_csv(char* filename){
    FILE* f = fopen(filename, "w");
    if(!f){
        printf("ERREUR: impossible d'ouvrir %s\n", filename);
        return;
    }
    fprintf(f, "algo,temps_clocks,depart,arriver,visite\n");
    for(int i = 0; i < last; i++){
        fprintf(f, "%s,%lu,%ld,%ld,%d\n",
            timer_stack[i].name,
            timer_stack[i].time,
            timer_stack[i].start_id,
            timer_stack[i].end_id,
            timer_stack[i].visited
        );
    }
    fclose(f);
    printf("Benchmark exporte dans : %s\n", filename);
}

//************************************
//*      Fonction pour Clé           *
//************************************

void init_key_tab(int nb_key){
    key_tab = malloc(nb_key * sizeof(long int*));
    srand(42);

    long int randStart = 0;
    long int randEnd = 0;

    for(int i = 0; i < nb_key; i++){
        key_tab[i]=malloc(sizeof(long int) * 2);
        randStart = graph[rand() % n]->id;
        randEnd = graph[rand() % n]->id;
        while (randStart == randEnd){
            randEnd = graph[rand() % n]->id;
        }
        key_tab[i][0] = randStart;
        key_tab[i][1] = randEnd;
        printf("%ld / %ld\n", key_tab[i][0], key_tab[i][1]);
    }
}

void free_key_tab(int nb_key){
    for(int i = 0; i<nb_key; i++){
        free(key_tab[i]);
        key_tab[i] = NULL;
    }
    free(key_tab);
    key_tab = NULL;
}