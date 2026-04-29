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

int estimate_shortcuts(int v_idx)
{
    int count = 0;
    for (int i = 0; i < graph[v_idx]->nb_relations; i++)
    {
        int u_idx = switch_id(graph[v_idx]->childs[i].end_id);
        if (u_idx == -1 || graph[u_idx]->contracte)
            continue;

        for (int j = i + 1; j < graph[v_idx]->nb_relations; j++)
        {
            int w_idx = switch_id(graph[v_idx]->childs[j].end_id);
            if (w_idx == -1 || graph[w_idx]->contracte)
                continue;

            count++;
        }
    }
    return count;
}
void affect_rank()
{
    int *importance = malloc(n * sizeof(int));
    int *order = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        if (graph[i] == NULL)
            continue;

        int deg = graph[i]->nb_relations;
        int shortcuts = estimate_shortcuts(i);

        importance[i] = shortcuts - deg;
        order[i] = i;
    }

    // tri des noeuds par importance croissante
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (importance[order[j]] < importance[order[i]])
            {
                int tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    // assignation des ranks
    for (int i = 0; i < n; i++)
    {
        graph[order[i]]->rank = i;
    }

    free(importance);
    free(order);
}
// -------------------------------------------------------
// chemiin_CH()
// Dijkstra witness search : de start_id a end_id
// en ignorant le noeud forbidden (le noeud qu'on contracte)
// et en ignorant les noeuds deja contractes
// -------------------------------------------------------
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

                    // witness search : dijkstra u->w en interdisant j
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
    // --- MOITIE 1 : start -> jonction via ch_forward ---
    // on remonte de jonction vers start et on stocke dans tmp[]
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
    // printf("%d\n", taille);
    //  afficher dans le bon sens (start en premier)
    for (int i = taille - 1; i >= 0; i--)
    {
        printf("%ld", tmp[i]);
        if (i > 0)
            printf(" -> ");
    }

    // --- MOITIE 2 : jonction -> end via ch_backward ---
    // ch_backward remonte de jonction vers end
    // on stocke puis affiche dans le bon sens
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

/*
    * Partie Structure CSR
    */

int CSR_estimate_shortcuts(int v_idx) {
    if (v_idx < 0 || v_idx >= g->nb_nodes) return 0;

    int count = 0;
    int start = g->offsets[v_idx];
    int end   = g->offsets[v_idx + 1];
    
    for (int i = start; i < end; i++) {
        int u_idx = find_node_index(g, g->all_edges[i].end_id);
        if (u_idx == -1 || contracte[u_idx]) continue;

        for (int j = i + 1; j < end; j++) {
            int w_idx = find_node_index(g, g->all_edges[j].end_id);
            
            if (w_idx == -1 || contracte[w_idx]) continue;

            count++;
        }
    }
    return count;
}
void CSR_affect_rank() {
    rank_ch   = malloc(g->nb_nodes * sizeof(int));
    contracte = calloc(g->nb_nodes, sizeof(int));
    int *importance = malloc(g->nb_nodes * sizeof(int));
    int *order      = malloc(g->nb_nodes * sizeof(int));
    for (int i = 0; i < g->nb_nodes; i++) {
        int deg       = get_nb_voisin(g, g->nodes[i].id);
        int shortcuts = CSR_estimate_shortcuts(i);
        importance[i] = shortcuts - deg;
        order[i]      = i;
    }
    // tri par importance croissante
    for (int i = 0; i < g->nb_nodes - 1; i++) {
        for (int j = i + 1; j < g->nb_nodes; j++) {
            if (importance[order[j]] < importance[order[i]]) {
                int tmp = order[i]; order[i] = order[j]; order[j] = tmp;
            }
        }
    }
    printf("fin boucle 2\n"); fflush(stdout);
    for (int i = 0; i < g->nb_nodes; i++) rank_ch[order[i]] = i;
    printf("fin boucle 3\n"); fflush(stdout);
    free(importance);
    free(order);
    printf("end\n"); fflush(stdout);
}
// -------------------------------------------------------
// chemiin_CH()
// Dijkstra witness search : de start_id a end_id
// en ignorant le noeud forbidden (le noeud qu'on contracte)
// et en ignorant les noeuds deja contractes
// -------------------------------------------------------
void CSR_chemiin_CH(long int start_id, long int end_id, int forbidden){
    CSR_init_djikstra(start_id);
    int end_index = find_node_index(g, end_id);

    for (int i = 0; i < n; i++)
    {
        int m = CSR_mindistd();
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
        int taille = get_nb_voisin(g, g->nodes[m].id);
        CSR_relation* voisins = get_voisin(g, g->nodes[m].id);
        for (int j = 0; j < taille; j++)
        {
            int voisin = find_node_index(g, voisins[j].end_id);
            if (voisin == -1)
                continue;
            if (voisin == forbidden)
                continue;
            if (contracte[voisin])
                continue;
            if (visited[voisin])
                continue;
            
            float d = voisins[j].distance;
            if (distances[m] + d < distances[voisin])
            {
                distances[voisin] = distances[m] + d;
                chemin[voisin] = g->nodes[m].id;
            }
        }
    }
}
/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre c'est noeud
*/
void CSR_add_shortcut(int u_idx, int w_idx, float dist){
    
    g->nb_edges+=2;
    CSR_relation *tmp = realloc(g->all_edges, g->nb_edges * sizeof(CSR_relation));
    if (!tmp)
    {
        perror("realloc u");
        return;
    }
    g->all_edges = tmp;
    int pos_u = g->offsets[u_idx + 1];
    for (int i = g->nb_edges - 2; i >= pos_u; i--) {
        g->all_edges[i + 1] = g->all_edges[i];
    }
    g->all_edges[pos_u].end_id  = g->nodes[w_idx].id;
    g->all_edges[pos_u].distance = dist;
    for (int i = u_idx + 1; i <= g->nb_nodes; i++) g->offsets[i]++;

    // Ajout côté w
    int pos_w = g->offsets[w_idx + 1];
    for (int i = g->nb_edges - 1; i >= pos_w; i--) {
        g->all_edges[i + 1] = g->all_edges[i];
    }
    g->all_edges[pos_w].end_id   = g->nodes[u_idx].id;
    g->all_edges[pos_w].distance = dist;
    for (int i = w_idx + 1; i <= g->nb_nodes; i++) g->offsets[i]++;
}

void CSR_contraction_graph() {
    printf("[INFO] Debut contraction CSR\n");
    int count = 0;
    for (int i = 0; i < g->nb_nodes; i++) contracte[i] = 0;

    for (int i = 0; i < g->nb_nodes; i++) {
        for (int j = 0; j < g->nb_nodes; j++) {
            if (rank_ch[j] != i) continue;

            int nb_v = get_nb_voisin(g, g->nodes[j].id);
            CSR_relation *voisins = get_voisin(g, g->nodes[j].id);

            for (int l = 0; l < nb_v - 1; l++) {
                int u_idx = find_node_index(g, voisins[l].end_id);
                if (u_idx == -1 || contracte[u_idx]) continue;

                for (int k = l + 1; k < nb_v; k++) {
                    int w_idx = find_node_index(g, voisins[k].end_id);
                    if (w_idx == -1 || contracte[w_idx]) continue;

                    float dist_via_v = voisins[l].distance + voisins[k].distance;
                    CSR_chemiin_CH(g->nodes[u_idx].id, g->nodes[w_idx].id, j);

                    if (distances[w_idx] > dist_via_v) {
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
    printf("[INFO] Fin contraction CSR — %d raccourcis ajoutes\n", count);
}

void CSR_recherche_up(long int start_id) {
    CSR_init_djikstra(start_id);

    for (int i = 0; i < g->nb_nodes; i++) {
        int m = CSR_mindistd();
        if (m == -1 || distances[m] == (float)INFINITY) break;

        put_visit(m);

        int nb_v = get_nb_voisin(g, g->nodes[m].id);
        CSR_relation *voisins = get_voisin(g, g->nodes[m].id);
        for (int j = 0; j < nb_v; j++) {
            int voisin = find_node_index(g, voisins[j].end_id);
            if (voisin == -1) continue;
            // filtre CH : seulement rank superieur
            if (rank_ch[voisin] <= rank_ch[m]) continue;
            if (visited[voisin]) continue;

            float d = voisins[j].distance;
            if (distances[m] + d < distances[voisin]) {
                distances[voisin] = distances[m] + d;
                chemin[voisin] = g->nodes[m].id;
            }
        }
    }
}

void CSR_reconstruire_chemin(int jonction,long int *ch_f, long int *ch_b) {
    long int tmp[g->nb_nodes];
    int taille = 0;

    int idx = jonction;
    tmp[taille++] = g->nodes[idx].id;
    while (ch_f[idx] != -1) {
        idx = find_node_index(g, ch_f[idx]);
        if (idx == -1) break;
        tmp[taille++] = g->nodes[idx].id;
    }
    for (int i = taille - 1; i >= 0; i--) {
        printf("%ld", tmp[i]);
        if (i > 0) printf(" -> ");
    }

    idx = jonction;
    while (ch_b[idx] != -1) {
        idx = find_node_index(g, ch_b[idx]);
        if (idx == -1) break;
        printf(" -> %ld", g->nodes[idx].id);
    }
    printf("\n");
}

void CSR_run_ch(long int start, long int end) {

    dist_forward = malloc(g->nb_nodes * sizeof(float));
    dist_backward = malloc(g->nb_nodes * sizeof(float));
    ch_f = malloc(g->nb_nodes * sizeof(long int));
    ch_b = malloc(g->nb_nodes * sizeof(long int));

    for (int i = 0; i < g->nb_nodes; i++) {
        dist_forward[i] = (float)INFINITY;
        dist_backward[i] = (float)INFINITY;
        ch_f[i] = -1;
        ch_b[i] = -1;
    }

    // FORWARD
    CSR_recherche_up(start);
    for (int i = 0; i < g->nb_nodes; i++) {
        dist_forward[i] = distances[i];
        ch_f[i] = chemin[i];
    }
    reset_var();

    // BACKWARD
    CSR_recherche_up(end);
    for (int i = 0; i < g->nb_nodes; i++) {
        dist_backward[i] = distances[i];
        ch_b[i] = chemin[i];
    }

    // jonction optimale
    float meilleur = (float)INFINITY;
    int jonction = -1;
    for (int i = 0; i < g->nb_nodes; i++) {
        if (dist_forward[i] == (float)INFINITY) continue;
        if (dist_backward[i] == (float)INFINITY) continue;
        float total = dist_forward[i] + dist_backward[i];
        if (total < meilleur) { meilleur = total; jonction = i; }
    }

    if (jonction == -1) {
        printf("CH CSR : aucun chemin trouve entre %ld et %ld\n", start, end);
    } else {
        printf("--- Résultat CSR CH ---\n");
        printf("Distance totale : %.2f m\n", meilleur);
        printf("Noeud jonction : %ld\n", g->nodes[jonction].id);
        printf("Itineraire : ");

        // Remontée vers le départ (Forward)
        int actuel = jonction;
        while (actuel != -1) {
            printf("%ld ", g->nodes[actuel].id);
            long int parent_id = ch_f[actuel];
            if (parent_id == -1) break;
            actuel = find_node_index(g, parent_id);
            if (actuel != -1) printf("<- ");
        }

        // On pourrait ajouter la partie Backward ici de la même manière
        printf("\n");
    }
    fflush(stdout);
}

void CSR_free_ch() {
    if(dist_forward) { free(dist_forward); dist_forward = NULL; }
    if(dist_backward) { free(dist_backward); dist_backward = NULL; }
    if(ch_f) { free(ch_f); ch_f = NULL; }
    if(ch_b) { free(ch_b); ch_b = NULL; }
}

void CSR_full_cleanup_ch() {
    CSR_free_ch();
    if (rank_ch) { free(rank_ch); rank_ch = NULL; }
    if (contracte) { free(contracte); contracte = NULL; }
}