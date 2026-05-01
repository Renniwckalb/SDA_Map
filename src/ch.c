#include "algo_dji.h"
#include "global_var.h"
#include "ch.h"

float *dist_forward;
float *dist_backward;
long int *ch_forward;
long int *ch_backward;

long int *ch_f;
long int *ch_b;

int *contracte;
int *rank_ch;

void affect_rank()
{
    int *order = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        order[i] = i;

    // tri par degre croissant
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (graph[order[j]]->nb_relations < graph[order[i]]->nb_relations)
            {
                int tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }

    for (int i = 0; i < n; i++)
        graph[order[i]]->rank = i;

    free(order);
}
// on va appliquer djikstra mais en va faire en sorte de d'eviter les noeuds qui sont deja contracte
void chemiin_CH(long int start_id, long int end_id, int forbidden)
{
    init_djikstra(start_id);
    int end_index = switch_id(end_id);

    for (int i = 0; i < n; i++)
    {
        int m = mindistd();
        if (m == -1 || distances[m] == (float)INFINITY)
            break;
        if (m == end_index)
            break;

        // ignorer le noeud contracte (forbidden)
        if (m == forbidden)
        {
            visited[m] = 1;
            continue;
        }

        put_visit(m);
        // on va ensuite verifier tout les voisin du noeuds en question mais on evite les noeud contracte
        int taille = graph[m]->nb_relations;
        for (int j = 0; j < taille; j++)
        {
            int voisin = switch_id(graph[m]->childs[j].end_id);
            if (voisin == -1)
                continue;
            if (voisin == forbidden)
                continue;
            if (graph[voisin]->contracte)
                continue;
            if (visited[voisin])
                continue;

            float d = graph[m]->childs[j].distance;
            if (distances[m] + d < distances[voisin])
            {
                distances[voisin] = distances[m] + d;
                chemin[voisin] = graph[m]->id;
            }
        }
    }
}

/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre c'est noeud
*/
void add_shortcut(int u_idx, int w_idx, float dist)
{
    graph[u_idx]->nb_relations++;
    relation *tmp_u = realloc(graph[u_idx]->childs, graph[u_idx]->nb_relations * sizeof(relation));
    if (!tmp_u)
    {
        perror("realloc u");
        return;
    }
    graph[u_idx]->childs = tmp_u;
    graph[u_idx]->childs[graph[u_idx]->nb_relations - 1].end_id = graph[w_idx]->id;
    graph[u_idx]->childs[graph[u_idx]->nb_relations - 1].distance = dist;

    // Ajout côté w
    graph[w_idx]->nb_relations++;
    relation *tmp_w = realloc(graph[w_idx]->childs, graph[w_idx]->nb_relations * sizeof(relation));
    if (!tmp_w)
    {
        perror("realloc w");
        return;
    }
    graph[w_idx]->childs = tmp_w;
    graph[w_idx]->childs[graph[w_idx]->nb_relations - 1].end_id = graph[u_idx]->id;
    graph[w_idx]->childs[graph[w_idx]->nb_relations - 1].distance = dist;
}

/*
    pour la contraction on prend un noeud et tous ces voisin et on remarque est ce que le chemin le plus court entre ces voisin passe par le noeud en question si oui on fait un shorcut sinon on en fait pas en revanche on ne peut pas prendre les noeud contracte on les "ignore";
*/
void contraction_graph()
{
    printf("[INFO] Debut contraction\n");
    int count = 0;

    // reset contracte
    for (int i = 0; i < n; i++)
        graph[i]->contracte = false;

    for (int i = 0; i < n; i++)
    {
        // trouver le noeud de rank i
        for (int j = 0; j < n; j++)
        {
            if (graph[j]->rank != i)
                continue;
            // trouver le premier voisin
            for (int l = 0; l < graph[j]->nb_relations - 1; l++)
            {
                //  prendre l'id du noeud afin de savoir si il est contracte
                int u_idx = switch_id(graph[j]->childs[l].end_id);
                if (u_idx == -1 || graph[u_idx]->contracte)
                    continue;
                // trouver le reste de ces voisin
                for (int k = l + 1; k < graph[j]->nb_relations; k++)
                {
                    //  prendre l'id du noeud afin de savoir si il est contracte
                    int w_idx = switch_id(graph[j]->childs[k].end_id);
                    if (w_idx == -1 || graph[w_idx]->contracte)
                        continue;

                    float dist_via_v = graph[j]->childs[l].distance + graph[j]->childs[k].distance;

                    // dijkstra u->w en interdisant j
                    chemiin_CH(graph[u_idx]->id, graph[w_idx]->id, j);

                    // si pas de chemin alternatif plus court -> raccourci necessaire
                    if (distances[w_idx] > dist_via_v)
                    {
                        add_shortcut(u_idx, w_idx, dist_via_v);
                        count++;
                    }
                }
            }
            graph[j]->contracte = true;
            break;
        }
    }

    printf("[INFO] Fin contraction — %d raccourcis ajoutes\n", count);
}

// afficher chaque noeud contracte
void afficher_contractes()
{
    // int count = 0;
    printf("\n===== NOEUDS CONTRACTES =====\n");
    for (int i = 0; i < n; i++)
    {
        if (graph[i]->contracte)
            printf("%ld\n", graph[i]->id);
    }
}
// on fait un djikstra sur tout et on prend que les voisin qui on un rank supp
void recherche_up(long int start_id)
{
    init_djikstra(start_id);

    for (int i = 0; i < n; i++)
    {
        int m = mindistd();
        if (m == -1 || distances[m] == (float)INFINITY)
            break;

        put_visit(m);

        int taille = graph[m]->nb_relations;
        for (int j = 0; j < taille; j++)
        {
            int voisin = switch_id(graph[m]->childs[j].end_id);
            if (voisin == -1)
                continue;

            // filtre CH : seulement rank superieur
            if (graph[voisin]->rank <= graph[m]->rank)
                continue;

            if (!visited[voisin])
            {
                float d = graph[m]->childs[j].distance;
                if (distances[m] + d < distances[voisin])
                {
                    distances[voisin] = distances[m] + d;
                    chemin[voisin] = graph[m]->id;
                }
            }
        }
    }
}

/*reconstruiction du chemin Reconstruit et affiche le chemin complet start -> end en passant par le noeud de jonction
ch_forward : tableau chemin du forward  (start -> jonction)
ch_backward: tableau chemin du backward (end   -> jonction)*/
void reconstruire_chemin(int jonction,long int *ch_forward, long int *ch_backward)
{
    // start -> jonction via ch_forward
    //  on remonte de jonction vers start et on stocke dans tmp[]
    long int tmp[n];
    int taille = 0;

    int idx = jonction;
    tmp[taille++] = graph[idx]->id;
    while (ch_forward[idx] != -1)
    {
        idx = switch_id(ch_forward[idx]);
        if (idx == -1)
            break;
        tmp[taille++] = graph[idx]->id;
    }
    //  afficher dans le bon sens (start en premier)
    for (int i = taille - 1; i >= 0; i--)
    {
        printf("%ld", tmp[i]);
        if (i > 0)
            printf(" -> ");
    }

    // jonction -> end via ch_backward
    //  ch_backward remonte de jonction vers end
    //  on stocke puis affiche dans le bon sens
    long int tmp2[n];
    int taille2 = 0;

    idx = jonction;
    while (ch_backward[idx] != -1)
    {
        idx = switch_id(ch_backward[idx]);
        if (idx == -1)
            break;
        tmp2[taille2++] = graph[idx]->id;
    }
    // printf("%d\n", taille2);
    //  afficher dans le bon sens (jonction+1 -> end)
    for (int i = 0; i <= taille2 - 1; i++)
    {
        printf(" -> %ld", tmp2[i]);
    }

    printf("\n");
}

/*Fonction principale CH :
forward  depuis start
backward depuis end
jonction = noeud qui minimise dist_forward + dist_backward
 affichage distance + chemin */
void run_ch(long int start, long int end)
{
    dist_forward = malloc(n * sizeof(float));
    dist_backward = malloc(n * sizeof(float));
    ch_forward = malloc(n * sizeof(long int));
    ch_backward = malloc(n * sizeof(long int));

    // FORWARD depuis start
    recherche_up(start);
    for (int i = 0; i < n; i++)
    {
        dist_forward[i] = distances[i];
        ch_forward[i] = chemin[i];
    }

    // BACKWARD depuis end (meme logique, montee vers rangs superieurs)
    recherche_up(end);
    for (int i = 0; i < n; i++)
    {
        dist_backward[i] = distances[i];
        ch_backward[i] = chemin[i];
    }

    // noeud atteint par les deux avec somme minimale
    float meilleur = (float)INFINITY;
    int jonction = -1;
    for (int i = 0; i < n; i++)
    {
        if (dist_forward[i] == (float)INFINITY)
            continue;
        if (dist_backward[i] == (float)INFINITY)
            continue;
        float total = dist_forward[i] + dist_backward[i];
        if (total < meilleur)
        {
            meilleur = total;
            jonction = i;
        }
    }

    if (jonction == -1)
    {
        printf("CH : aucun chemin trouve entre %ld et %ld\n", start, end);
    }
    else
    {
        printf("--- Résultat CH ---\n");
        printf("Distance totale : %.2f\n", meilleur);
        printf("Noeud jonction  : %ld (rank %d)\n",
        graph[jonction]->id, graph[jonction]->rank);
        printf("Itineraire : ");
        reconstruire_chemin(jonction, ch_forward, ch_backward);
    }
}
//liberation de memoire
void free_ch(){
    if(dist_forward) { free(dist_forward); dist_forward = NULL; }
    if(dist_backward) { free(dist_backward); dist_backward = NULL; }
    if(ch_forward) { free(ch_forward); ch_forward = NULL; }
    if(ch_backward) { free(ch_backward); ch_backward = NULL; }
}

//************************************
//*        Fonction pour CSR         *
//************************************

typedef struct {
    int u_idx;
    int w_idx;
    float dist;
} Shortcut;
 
static Shortcut *sc_list   = NULL;
static int       sc_count  = 0;
static int       sc_cap    = 0;
 
static void sc_push(int u, int w, float d)
{
    if (sc_count == sc_cap)
    {
        sc_cap = sc_cap ? sc_cap * 2 : 64;
        Shortcut *tmp = realloc(sc_list, sc_cap * sizeof(Shortcut));
        if (!tmp) { perror("realloc sc_list"); return; }
        sc_list = tmp;
    }
    sc_list[sc_count++] = (Shortcut){u, w, d};
}
 
/* Applique tous les raccourcis accumules dans g apres la contraction. */
static void sc_flush()
{
    if (sc_count == 0) return;
 
    /* Compte les raccourcis par noeud source (u et w, car bidirectionnel) */
    int *extra = calloc(g->nb_nodes, sizeof(int));
    if (!extra) { perror("calloc extra"); return; }
 
    for (int i = 0; i < sc_count; i++)
    {
        extra[sc_list[i].u_idx]++;
        extra[sc_list[i].w_idx]++;
    }
 
    /* Nouveaux offsets */
    int new_total = g->nb_edges + 2 * sc_count;
    int *new_off  = malloc((g->nb_nodes + 1) * sizeof(int));
    if (!new_off) { perror("malloc new_off"); free(extra); return; }
 
    int cum = 0;
    for (int i = 0; i < g->nb_nodes; i++)
    {
        new_off[i] = cum;
        cum += (g->offsets[i + 1] - g->offsets[i]) + extra[i];
    }
    new_off[g->nb_nodes] = cum;
 
    /* Nouveau tableau d'aretes */
    CSR_relation *new_edges = malloc(new_total * sizeof(CSR_relation));
    if (!new_edges) { perror("malloc new_edges"); free(extra); free(new_off); return; }
 
    /* Copie les aretes existantes aux nouvelles positions */
    int *write = malloc(g->nb_nodes * sizeof(int));
    if (!write) { perror("malloc write"); free(extra); free(new_off); free(new_edges); return; }
 
    for (int i = 0; i < g->nb_nodes; i++)
    {
        write[i] = new_off[i];
        int old_start = g->offsets[i];
        int old_end   = g->offsets[i + 1];
        for (int j = old_start; j < old_end; j++)
            new_edges[write[i]++] = g->all_edges[j];
    }
 
    /* Insere les raccourcis */
    for (int i = 0; i < sc_count; i++)
    {
        int u = sc_list[i].u_idx;
        int w = sc_list[i].w_idx;
        float d = sc_list[i].dist;
 
        new_edges[write[u]].end_id   = g->nodes[w].id;
        new_edges[write[u]].distance = d;
        write[u]++;
 
        new_edges[write[w]].end_id   = g->nodes[u].id;
        new_edges[write[w]].distance = d;
        write[w]++;
    }
 
    free(g->all_edges);
    free(g->offsets);
    free(write);
    free(extra);
 
    g->all_edges = new_edges;
    g->offsets   = new_off;
    g->nb_edges  = new_total;
 
    free(sc_list);
    sc_list  = NULL;
    sc_count = 0;
    sc_cap   = 0;
}
 
/* -----------------------------------------------------------
 * CSR_affect_rank : tri par degre croissant (miroir non-CSR)
 * ----------------------------------------------------------- */
void CSR_affect_rank()
{
    rank_ch   = malloc(g->nb_nodes * sizeof(int));
    contracte = calloc(g->nb_nodes, sizeof(int));
 
    int *order = malloc(g->nb_nodes * sizeof(int));
    if (!rank_ch || !contracte || !order)
    {
        perror("CSR_affect_rank malloc");
        return;
    }
 
    for (int i = 0; i < g->nb_nodes; i++)
        order[i] = i;
 
    /* tri par degre croissant — meme logique que affect_rank() */
    for (int i = 0; i < g->nb_nodes - 1; i++)
        for (int j = i + 1; j < g->nb_nodes; j++)
        {
            int deg_i = g->offsets[order[i] + 1] - g->offsets[order[i]];
            int deg_j = g->offsets[order[j] + 1] - g->offsets[order[j]];
            if (deg_j < deg_i)
            {
                int tmp  = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
 
    for (int i = 0; i < g->nb_nodes; i++)
        rank_ch[order[i]] = i;
 
    free(order);
}
 
/* -----------------------------------------------------------
 * CSR_chemiin_CH : Dijkstra witness search (miroir non-CSR)
 * ----------------------------------------------------------- */
void CSR_chemiin_CH(long int start_id, long int end_id, int forbidden)
{
    CSR_init_djikstra(start_id);
    int end_index = find_node_index(g, end_id);
 
    for (int i = 0; i < g->nb_nodes; i++)
    {
        int m = CSR_mindistd();
        if (m == -1 || distances[m] == (float)INFINITY)
            break;
        if (m == end_index)
            break;
 
        if (m == forbidden)
        {
            visited[m] = 1;
            continue;
        }
 
        put_visit(m);
 
        int nb_v = g->offsets[m + 1] - g->offsets[m];
        int base  = g->offsets[m];
        for (int j = 0; j < nb_v; j++)
        {
            int voisin = find_node_index(g, g->all_edges[base + j].end_id);
            if (voisin == -1)       continue;
            if (voisin == forbidden) continue;
            if (contracte[voisin])  continue;
            if (visited[voisin])    continue;
 
            float d = g->all_edges[base + j].distance;
            if (distances[m] + d < distances[voisin])
            {
                distances[voisin] = distances[m] + d;
                chemin[voisin]    = g->nodes[m].id;
            }
        }
    }
}
 
/* -----------------------------------------------------------
 * CSR_add_shortcut : enregistre un raccourci (flush differe)
 * ----------------------------------------------------------- */
void CSR_add_shortcut(int u_idx, int w_idx, float dist)
{
    sc_push(u_idx, w_idx, dist);
}
 
/* -----------------------------------------------------------
 * CSR_contraction_graph : miroir exact de contraction_graph()
 * ----------------------------------------------------------- */
void CSR_contraction_graph()
{
    printf("[INFO] Debut contraction CSR\n");
    int count = 0;
 
    for (int i = 0; i < g->nb_nodes; i++)
        contracte[i] = 0;
 
    for (int i = 0; i < g->nb_nodes; i++)
    {
        for (int j = 0; j < g->nb_nodes; j++)
        {
            if (rank_ch[j] != i) continue;
 
            int nb_v = g->offsets[j + 1] - g->offsets[j];
            int base  = g->offsets[j];
 
            for (int l = 0; l < nb_v - 1; l++)
            {
                int u_idx = find_node_index(g, g->all_edges[base + l].end_id);
                if (u_idx == -1 || contracte[u_idx]) continue;
 
                for (int k = l + 1; k < nb_v; k++)
                {
                    int w_idx = find_node_index(g, g->all_edges[base + k].end_id);
                    if (w_idx == -1 || contracte[w_idx]) continue;
 
                    float dist_via_v = g->all_edges[base + l].distance
                                     + g->all_edges[base + k].distance;
 
                    CSR_chemiin_CH(g->nodes[u_idx].id, g->nodes[w_idx].id, j);
 
                    if (distances[w_idx] > dist_via_v)
                    {
                        CSR_add_shortcut(u_idx, w_idx, dist_via_v);
                        count++;
                    }
                    reset_var();
                }
            }
            contracte[j] = 1;
            break;
        }
    }
 
    /* Applique tous les raccourcis en une seule passe */
    sc_flush();
 
    printf("[INFO] Fin contraction CSR — %d raccourcis ajoutes\n", count);
}
 
/* -----------------------------------------------------------
 * CSR_afficher_contractes
 * ----------------------------------------------------------- */
void CSR_afficher_contractes()
{
    printf("\n===== NOEUDS CONTRACTES (CSR) =====\n");
    for (int i = 0; i < g->nb_nodes; i++)
        if (contracte[i])
            printf("%ld\n", g->nodes[i].id);
}
 
/* -----------------------------------------------------------
 * CSR_recherche_up : montee vers les rangs superieurs (miroir)
 * ----------------------------------------------------------- */
void CSR_recherche_up(long int start_id)
{
    CSR_init_djikstra(start_id);
 
    for (int i = 0; i < g->nb_nodes; i++)
    {
        int m = CSR_mindistd();
        if (m == -1 || distances[m] == (float)INFINITY) break;
 
        put_visit(m);
 
        int nb_v = g->offsets[m + 1] - g->offsets[m];
        int base  = g->offsets[m];
        for (int j = 0; j < nb_v; j++)
        {
            int voisin = find_node_index(g, g->all_edges[base + j].end_id);
            if (voisin == -1) continue;
            if (rank_ch[voisin] <= rank_ch[m]) continue;
            if (visited[voisin]) continue;
 
            float d = g->all_edges[base + j].distance;
            if (distances[m] + d < distances[voisin])
            {
                distances[voisin] = distances[m] + d;
                chemin[voisin]    = g->nodes[m].id;
            }
        }
    }
}
 
/* -----------------------------------------------------------
 * CSR_reconstruire_chemin (miroir)
 * ----------------------------------------------------------- */
void CSR_reconstruire_chemin(int jonction, long int *ch_fwd, long int *ch_bwd)
{
    long int tmp[g->nb_nodes];
    int taille = 0;
 
    int idx = jonction;
    tmp[taille++] = g->nodes[idx].id;
    while (ch_fwd[idx] != -1)
    {
        idx = find_node_index(g, ch_fwd[idx]);
        if (idx == -1) break;
        tmp[taille++] = g->nodes[idx].id;
    }
    for (int i = taille - 1; i >= 0; i--)
    {
        printf("%ld", tmp[i]);
        if (i > 0) printf(" -> ");
    }
 
    idx = jonction;
    while (ch_bwd[idx] != -1)
    {
        idx = find_node_index(g, ch_bwd[idx]);
        if (idx == -1) break;
        printf(" -> %ld", g->nodes[idx].id);
    }
    printf("\n");
}
 
/* -----------------------------------------------------------
 * CSR_run_ch (miroir de run_ch)
 * ----------------------------------------------------------- */
void CSR_run_ch(long int start, long int end)
{
    dist_forward  = malloc(g->nb_nodes * sizeof(float));
    dist_backward = malloc(g->nb_nodes * sizeof(float));
    ch_f          = malloc(g->nb_nodes * sizeof(long int));
    ch_b          = malloc(g->nb_nodes * sizeof(long int));
 
    for (int i = 0; i < g->nb_nodes; i++)
    {
        dist_forward[i]  = (float)INFINITY;
        dist_backward[i] = (float)INFINITY;
        ch_f[i] = -1;
        ch_b[i] = -1;
    }
 
    /* FORWARD */
    CSR_recherche_up(start);
    for (int i = 0; i < g->nb_nodes; i++)
    {
        dist_forward[i] = distances[i];
        ch_f[i]         = chemin[i];
    }
    reset_var();
 
    /* BACKWARD */
    CSR_recherche_up(end);
    for (int i = 0; i < g->nb_nodes; i++)
    {
        dist_backward[i] = distances[i];
        ch_b[i]          = chemin[i];
    }
 
    /* Jonction optimale */
    float meilleur = (float)INFINITY;
    int jonction = -1;
    for (int i = 0; i < g->nb_nodes; i++)
    {
        if (dist_forward[i]  == (float)INFINITY) continue;
        if (dist_backward[i] == (float)INFINITY) continue;
        float total = dist_forward[i] + dist_backward[i];
        if (total < meilleur) { meilleur = total; jonction = i; }
    }
 
    if (jonction == -1)
        printf("CH CSR : aucun chemin trouve entre %ld et %ld\n", start, end);
    else
    {
        printf("--- Résultat CSR CH ---\n");
        printf("Distance totale : %.2f m\n", meilleur);
        printf("Noeud jonction  : %ld (rank %d)\n",
               g->nodes[jonction].id, rank_ch[jonction]);
        printf("Itineraire : ");
        CSR_reconstruire_chemin(jonction, ch_f, ch_b);
    }
    fflush(stdout);
}
 
/* -----------------------------------------------------------
 * Liberations memoire
 * ----------------------------------------------------------- */
void CSR_free_ch()
{
    if (dist_forward)  { free(dist_forward);  dist_forward  = NULL; }
    if (dist_backward) { free(dist_backward); dist_backward = NULL; }
    if (ch_f)          { free(ch_f);          ch_f          = NULL; }
    if (ch_b)          { free(ch_b);          ch_b          = NULL; }
}
 
void CSR_full_cleanup_ch()
{
    CSR_free_ch();
    if (rank_ch)   { free(rank_ch);   rank_ch   = NULL; }
    if (contracte) { free(contracte); contracte = NULL; }
    /* sc_list est libere dans sc_flush, mais par securite : */
    if (sc_list)   { free(sc_list);   sc_list   = NULL; sc_count = 0; sc_cap = 0; }
}

void convert_dynamic_to_csr()
{
    printf("[INFO] Conversion du graphe dynamique contracte vers CSR...\n");

    // 1. Compter le nombre total d'arêtes (incluant les raccourcis)
    int n_edges = 0;
    for (int i = 0; i < n; i++) {
        n_edges += graph[i]->nb_relations;
    }

    // 2. Initialiser le graphe CSR 
    // g est assumé être la variable globale de type CSR_graph*
    if (g != NULL) destroy_graph(g);
    g = init_graph(n, n_edges);

    // Allouer les tableaux annexes pour la recherche CH CSR
    if (!rank_ch) rank_ch = malloc(n * sizeof(int));
    if (!contracte) contracte = calloc(n, sizeof(int)); // Gardé pour la compatibilité mémoire

    // 3. Copier les noeuds
    for (int i = 0; i < n; i++) {
        g->nodes[i].id = graph[i]->id;
        g->nodes[i].x = graph[i]->x;
        g->nodes[i].y = graph[i]->y;
    }

    // IMPORTANT : On trie les noeuds par ID pour que find_node_index() fonctionne
    qsort(g->nodes, n, sizeof(CSR_node), compare_nodes);

    // 4. Calculer les offsets et copier les arêtes
    int current_offset = 0;
    for (int i = 0; i < n; i++) {
        g->offsets[i] = current_offset;

        // Retrouver l'index d'origine dans le graphe dynamique
        int dyn_idx = switch_id(g->nodes[i].id);

        // Synchroniser le rang CH pour ce noeud
        rank_ch[i] = graph[dyn_idx]->rank;

        // Copier toutes les arêtes (arêtes de base + raccourcis CH)
        for (int j = 0; j < graph[dyn_idx]->nb_relations; j++) {
            g->all_edges[current_offset].end_id = graph[dyn_idx]->childs[j].end_id;
            g->all_edges[current_offset].distance = graph[dyn_idx]->childs[j].distance;
            current_offset++;
        }
    }
    g->offsets[n] = current_offset;

    printf("[INFO] Conversion CSR terminee (%d noeuds, %d aretes).\n", n, n_edges);
}