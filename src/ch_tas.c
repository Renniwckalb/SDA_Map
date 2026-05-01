#include "tas.h"
#include "global_var.h"
#include "tas.h"
#include "node.h"
#include "tab.h"
#include "algo_dji_tas.h"
#include "ch_tas.h"

float *tas_dist_forward;
float *tas_dist_backward;
long int *tas_ch_forward;
long int *tas_ch_backward;

int *tas_contracte;
int *tas_rank_ch;

// on va classer les noeuds en fonction de le nombre de relation
void tas_affect_rank()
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
// on va appliquer djikstra mais en va faire en sorte de d'eviter les noeuds qui sont deja contracte et le noeud a ignorer
void tas_chemiin_CH(long int start_id, long int end_id, int forbidden)
{
    // initialisation
    heap *h = create_heap(n);
    init_tas_djikstra(start_id, h);
    int end_index = switch_id(end_id);

    while (!empty_head(h))
    {
        heap_node cur = extraire_min(h);
        int m = cur.idx;

        if (visited[m])
            continue;
        if (m == end_index)
            break;
        if (distances[m] == (float)INFINITY)
            break;

        // ignorer le noeud forbidden
        if (m == forbidden)
        {
            visited[m] = 1;
            continue;
        }

        put_visit(m);
        // on va ensuite verifier tout les voisin du noeuds en question mais on evite les noeud contracte et le noeud qu'on ignore
        for (int j = 0; j < graph[m]->nb_relations; j++)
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
                ajouter_un(h, voisin, distances[voisin]);
            }
        }
    }
    liberer_heap(h);
}

/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre ces noeud*/
void tas_add_shortcut(int u_idx, int w_idx, float dist)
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
void tas_contraction_graph()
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

                    //dijkstra u->w en interdisant j
                    tas_chemiin_CH(graph[u_idx]->id, graph[w_idx]->id, j);

                    // si pas de chemin alternatif plus court -> raccourci necessaire
                    if (distances[w_idx] > dist_via_v)
                    {
                        tas_add_shortcut(u_idx, w_idx, dist_via_v);
                        count++;
                    }
                    for (int x = 0; x < n; x++){
                        distances[x] = INFINITY;
                        visited[x]   = 0;
                        chemin[x]    = -1;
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
void tas_afficher_contractes()
{
    // int count = 0;
    printf("\n===== NOEUDS CONTRACTES =====\n");
    for (int i = 0; i < n; i++)
    {
        if (graph[i]->contracte)
            printf("%ld\n", graph[i]->id);
    }
}
// on fait un djikstra et on prend que les voisin qui on un rank supp
void tas_recherche_up(long int start_id)
{
    // initialisation

    heap *h = create_heap(n);
    init_tas_djikstra(start_id, h);

    while (!empty_head(h))
    {
        heap_node cur = extraire_min(h);
        int m = cur.idx;

        if (visited[m])
            continue;
        if (distances[m] == (float)INFINITY)
            break;

        put_visit(m);

        for (int j = 0; j < graph[m]->nb_relations; j++)
        {
            int voisin = switch_id(graph[m]->childs[j].end_id);
            if (voisin == -1)
                continue;

            // filtre CH : seulement rank superieur
            if (graph[voisin]->rank <= graph[m]->rank)
                continue;
            if (visited[voisin])
                continue;

            float d = graph[m]->childs[j].distance;
            if (distances[m] + d < distances[voisin])
            {
                distances[voisin] = distances[m] + d;
                chemin[voisin] = graph[m]->id;
                ajouter_un(h, voisin, distances[voisin]);
            }
        }
    }
    liberer_heap(h);
}

void tas_reconstruire_chemin(int jonction, long int *tas_ch_forward, long int *tas_ch_backward)
{
    // malloc au lieu de VLA
    long int *tmp  = malloc(n * sizeof(long int));
    long int *tmp2 = malloc(n * sizeof(long int));

    int taille = 0;
    int idx = jonction;
    tmp[taille++] = graph[idx]->id;
    while (tas_ch_forward[idx] != -1){
        idx = switch_id(tas_ch_forward[idx]);
        if (idx == -1) break;
        tmp[taille++] = graph[idx]->id;
    }
    for (int i = taille - 1; i >= 0; i--){
        printf("%ld", tmp[i]);
        if (i > 0) printf(" -> ");
    }

    int taille2 = 0;
    idx = jonction;
    while (tas_ch_backward[idx] != -1){
        idx = switch_id(tas_ch_backward[idx]);
        if (idx == -1) break;
        tmp2[taille2++] = graph[idx]->id;
    }
    for (int i = 0; i <= taille2 - 1; i++){
        printf(" -> %ld", tmp2[i]);
    }
    printf("\n");

    //libérer
    free(tmp);
    free(tmp2);
}

/* Fonction principale CH :
forward  depuis start
backward depuis end
jonction = noeud qui minimise tas_dist_forward + tas_dist_backward
affichage distance + chemin*/

void tas_run_ch(long int start, long int end)
{
    float *tas_dist_forward = malloc(n * sizeof(float));
    float *tas_dist_backward = malloc(n * sizeof(float));
    long int *tas_ch_forward = malloc(n * sizeof(long int));
    long int *tas_ch_backward = malloc(n * sizeof(long int));

    // FORWARD depuis start
    tas_recherche_up(start);
    for (int i = 0; i < n; i++)
    {
        tas_dist_forward[i] = distances[i];
        tas_ch_forward[i] = chemin[i];
    }

    // BACKWARD depuis end (meme logique, montee vers rangs superieurs)
    tas_recherche_up(end);
    for (int i = 0; i < n; i++)
    {
        tas_dist_backward[i] = distances[i];
        tas_ch_backward[i] = chemin[i];
    }

    // noeud atteint par les deux avec somme minimale
    float meilleur = (float)INFINITY;
    int jonction = -1;
    for (int i = 0; i < n; i++)
    {
        if (tas_dist_forward[i] == (float)INFINITY)
            continue;
        if (tas_dist_backward[i] == (float)INFINITY)
            continue;
        float total = tas_dist_forward[i] + tas_dist_backward[i];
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
        printf("--- Résultat Tas CH ---\n");
        printf("Distance totale : %.2f\n", meilleur);
        printf("Noeud jonction  : %ld (rank %d)\n",
        graph[jonction]->id, graph[jonction]->rank);
        printf("Itineraire : ");
        tas_reconstruire_chemin(jonction,tas_ch_forward, tas_ch_backward);
    }
}
void free_tas_ch(){
    if(tas_dist_forward) { free(tas_dist_forward); tas_dist_forward = NULL; }
    if(tas_dist_backward) { free(tas_dist_backward); tas_dist_backward = NULL; }
    if(tas_ch_forward) { free(tas_ch_forward); tas_ch_forward = NULL; }
    if(tas_ch_backward) { free(tas_ch_backward); tas_ch_backward = NULL; }
}



//************************************
//*        Fonction pour CSR         *
//************************************

// on va classer les noeuds en fonction de le nombre de relation
void CSR_tas_affect_rank()
{
    tas_rank_ch   = malloc(g->nb_nodes * sizeof(int));
    tas_contracte = calloc(g->nb_nodes, sizeof(int));

    int *importance = malloc(g->nb_nodes * sizeof(int));
    int *order      = malloc(g->nb_nodes * sizeof(int));

    for (int i = 0; i < g->nb_nodes; i++){
        int deg = get_nb_voisin(g, g->nodes[i].id);
        importance[i] = -deg; // plus de voisins = contracté plus tard
        order[i] = i;
    }
    // tri par importance croissante
    for (int i = 0; i < g->nb_nodes - 1; i++)
        for (int j = i + 1; j < g->nb_nodes; j++)
            if (importance[order[j]] < importance[order[i]]){
                int tmp = order[i]; order[i] = order[j]; order[j] = tmp;
            }

    for (int i = 0; i < g->nb_nodes; i++)
        tas_rank_ch[order[i]] = i;
    // DEBUG
    printf("tas_rank_ch[0]=%d tas_rank_ch[%d]=%d\n", tas_rank_ch[0], g->nb_nodes-1, tas_rank_ch[g->nb_nodes-1]);
    free(importance);
    free(order);
}

// on va appliquer djikstra mais en va faire en sorte de d'eviter les noeuds qui sont deja contracte et le noeud a ignorer
void CSR_tas_chemiin_CH_CSR(long int start_id, long int end_id, int forbidden)
{
    // 1. Création du tas et initialisation
    heap *h = create_heap(g->nb_nodes);
    CSR_init_tas_djikstra(start_id, h); // Utilise la fonction de algo_dji_csr.c
    int end_index = find_node_index(g, end_id);

    while (!empty_head(h))
    {
        heap_node cur = extraire_min(h);
        int m = cur.idx;

        if (visited[m])
            continue;
        if (m == end_index)
            break;
        if (distances[m] == (float)INFINITY)
            break;

        // Ignorer le noeud forbidden (index interne)
        if (m == forbidden)
        {
            visited[m] = 1;
            continue;
        }

        put_visit(m);

        // ACCÈS CSR : Récupération des voisins via offsets
        int nb_v = get_nb_voisin(g, g->nodes[m].id);
        CSR_relation *voisins = get_voisin(g, g->nodes[m].id);

        for (int i = 0; i < nb_v; i++)
        {
            int voisin_idx = find_node_index(g, voisins[i].end_id);

            if (voisin_idx == -1 || voisin_idx == forbidden)
                continue;
            if (tas_contracte[voisin_idx])
                continue;
            // Note : il faudra ajouter l'attribut 'contracte' et 'rank' à votre structure CSR_node
            // ou utiliser un tableau externe pour ces données.
            if (visited[voisin_idx])
                continue;

            float d = voisins[i].distance;
            if (distances[m] + d < distances[voisin_idx])
            {
                distances[voisin_idx] = distances[m] + d;
                chemin[voisin_idx] = g->nodes[m].id;
                ajouter_un(h, voisin_idx, distances[voisin_idx]);
            }
        }
    }
    liberer_heap(h);
}

/*si on remarque qu'on peut ajouter un raccourci alors on ajoute le nombre
de relation entre ces noeud*/
void CSR_tas_add_shortcut(int u_idx, int w_idx, float dist)
{

    g->nb_edges += 2;
    CSR_relation *tmp = realloc(g->all_edges, g->nb_edges * sizeof(CSR_relation));
    if (!tmp)
    {
        perror("realloc u");
        return;
    }
    g->all_edges = tmp;
    int pos_u = g->offsets[u_idx + 1];
    for (int i = g->nb_edges - 2; i >= pos_u; i--)
    {
        g->all_edges[i + 1] = g->all_edges[i];
    }
    g->all_edges[pos_u].end_id = g->nodes[w_idx].id;
    g->all_edges[pos_u].distance = dist;
    for (int i = u_idx + 1; i <= g->nb_nodes; i++)
        g->offsets[i]++;

    // Ajout côté w
    int pos_w = g->offsets[w_idx + 1];
    for (int i = g->nb_edges - 1; i >= pos_w; i--)
    {
        g->all_edges[i + 1] = g->all_edges[i];
    }
    g->all_edges[pos_w].end_id = g->nodes[u_idx].id;
    g->all_edges[pos_w].distance = dist;
    for (int i = w_idx + 1; i <= g->nb_nodes; i++)
        g->offsets[i]++;
}

/*
    pour la contraction on prend un noeud et tous ces voisin et on remarque est ce que le chemin le plus court entre ces voisin passe par le noeud en question si oui on fait un shorcut sinon on en fait pas en revanche on ne peut pas prendre les noeud contracte on les "ignore";
*/
void CSR_tas_contraction_graph()
{

    int count = 0;
    for (int i = 0; i < g->nb_nodes; i++)
        tas_contracte[i] = 0;

    for (int i = 0; i < g->nb_nodes; i++)
    {
        for (int j = 0; j < g->nb_nodes; j++)
        {
            if (tas_rank_ch[j] != i)
                continue;

            int nb_v = get_nb_voisin(g, g->nodes[j].id);
            CSR_relation *voisins = get_voisin(g, g->nodes[j].id);
            
            for (int l = 0; l < nb_v - 1; l++)
            {
                int u_idx = find_node_index(g, voisins[l].end_id);
                if (u_idx == -1 || tas_contracte[u_idx])
                    continue;

                for (int k = l + 1; k < nb_v; k++)
                {
                    int w_idx = find_node_index(g, voisins[k].end_id);
                    if (w_idx == -1 || tas_contracte[w_idx])
                        continue;

                    float dist_via_v = voisins[l].distance + voisins[k].distance;
                    CSR_tas_chemiin_CH_CSR(g->nodes[u_idx].id, g->nodes[w_idx].id, j);

                    if (distances[w_idx] > dist_via_v)
                    {
                        CSR_tas_add_shortcut(u_idx, w_idx, dist_via_v);
                        count++;
                    }
                    if (distances && visited && chemin){
                        for (int x = 0; x < g->nb_nodes; x++){
                            distances[x] = INFINITY;
                            visited[x]   = 0;
                            chemin[x]    = -1;
                        }
                    }
                }
            }
            tas_contracte[j] = 1;
            break;
        }
    }
    printf("[INFO] Fin contraction CSR — %d raccourcis ajoutes\n", count);
}

// afficher chaque noeud contracte
// on fait un djikstra et on prend que les voisin qui on un rank supp
void CSR_tas_recherche_up(long int start_id)
{
    // 1. Création du tas et initialisation
    heap *h = create_heap(g->nb_nodes);
    CSR_init_tas_djikstra(start_id, h); // Utilise la fonction de algo_dji_csr.c

    while (!empty_head(h))
    {
        // 2. Extraction du nœud le plus proche (Log n)
        heap_node cur = extraire_min(h);
        int m = cur.idx;

        // Protections classiques
        if (visited[m])
            continue;
        if (distances[m] == (float)INFINITY)
            break;

        put_visit(m);

        // 3. Accès aux voisins via la structure CSR
        int nb_v = get_nb_voisin(g, g->nodes[m].id);           //
        CSR_relation *voisins = get_voisin(g, g->nodes[m].id); //

        for (int j = 0; j < nb_v; j++)
        {
            // Traduction ID -> Index interne
            int v_idx = find_node_index(g, voisins[j].end_id); //
            if (v_idx == -1)
                continue;

            // 4. Filtre CH : On ne monte que vers les rangs supérieurs
            // Utilise votre tableau global tas_rank_ch
            if (tas_rank_ch[v_idx] <= tas_rank_ch[m])
                continue;

            if (visited[v_idx])
                continue;

            float d = voisins[j].distance;
            if (distances[m] + d < distances[v_idx])
            {
                distances[v_idx] = distances[m] + d;
                chemin[v_idx] = g->nodes[m].id; // On stocke l'ID réel du parent

                // Mise à jour ou ajout dans le tas
                ajouter_un(h, v_idx, distances[v_idx]);
            }
        }
    }
    liberer_heap(h);
}

void CSR_tas_reconstruire_chemin(int jonction, long int *tas_ch_forward, long int *tas_ch_backward)
{
    //malloc
    long int *tmp  = malloc(g->nb_nodes * sizeof(long int));
    long int *tmp2 = malloc(g->nb_nodes * sizeof(long int));

    int taille = 0;

    int idx = jonction;
    tmp[taille++] = g->nodes[idx].id;
    while (tas_ch_forward[idx] != -1)
    {
        idx = find_node_index(g, tas_ch_forward[idx]);
        if (idx == -1)
            break;
        tmp[taille++] = g->nodes[idx].id;
    }
    for (int i = taille - 1; i >= 0; i--)
    {
        printf("%ld", tmp[i]);
        if (i > 0)
            printf(" -> ");
    }

    int taille2 = 0;

    idx = jonction;
    while (tas_ch_backward[idx] != -1)
    {
        idx = find_node_index(g, tas_ch_backward[idx]);
        if (idx == -1)
            break;
        tmp2[taille2++] = g->nodes[idx].id;
    }
    //  afficher dans le bon sens (jonction+1 -> end)
    for (int i = 0; i <= taille2 - 1; i++)
    {
        printf(" -> %ld", tmp2[i]);
    }

    printf("\n");
    //libérer
    free(tmp);
    free(tmp2);
}

/* Fonction principale CH :
forward  depuis start
backward depuis end
jonction = noeud qui minimise tas_dist_forward + tas_dist_backward
affichage distance + chemin*/

void CSR_tas_run_ch(long int start, long int end)
{

    float *tas_dist_forward  = malloc(g->nb_nodes * sizeof(float));
    float *tas_dist_backward = malloc(g->nb_nodes * sizeof(float));
    long int *tas_ch_forward  = malloc(g->nb_nodes * sizeof(long int));
    long int *tas_ch_backward = malloc(g->nb_nodes * sizeof(long int));

    // FORWARD
    CSR_tas_recherche_up(start);
    for (int i = 0; i < g->nb_nodes; i++)
    {
        tas_dist_forward[i] = distances[i];
        tas_ch_forward[i] = chemin[i];
    }
    reset_var();
    // BACKWARD
    CSR_tas_recherche_up(end);

    for (int i = 0; i < g->nb_nodes; i++)
    {
        tas_dist_backward[i] = distances[i];
        tas_ch_backward[i] = chemin[i];
    }

    // jonction optimale
    float meilleur = (float)INFINITY;
    int jonction = -1;
    for (int i = 0; i < g->nb_nodes; i++)
    {
        if (tas_dist_forward[i] == (float)INFINITY)
            continue;
        if (tas_dist_backward[i] == (float)INFINITY)
            continue;
        float total = tas_dist_forward[i] + tas_dist_backward[i];
        if (total < meilleur)
        {
            meilleur = total;
            jonction = i;
        }
    }
    if (jonction == -1)
    {
        printf("CSR Tas CH : aucun chemin trouve entre %ld et %ld\n", start, end);
    }
    else
    {
        printf("--- Résultat CSR Tas CH ---\n");
        printf("Distance totale : %.2f\n", meilleur);
        printf("Noeud jonction  : %ld (rank %d)\n", g->nodes[jonction].id, tas_rank_ch[jonction]);
        printf("Itineraire : ");
        CSR_tas_reconstruire_chemin(jonction, tas_ch_forward, tas_ch_backward);
    }

}

void tas_ch_free()
{
    free(tas_rank_ch);
    tas_rank_ch = NULL;
    free(tas_contracte);
    tas_contracte = NULL;
}

void convert_dynamic_to_csr_tas()
{
    printf("[INFO] Conversion du graphe dynamique vers CSR (Tas)...\n");

    // 1. Compter les arêtes totales (avec les raccourcis)
    int n_edges = 0;
    for (int i = 0; i < n; i++) {
        n_edges += graph[i]->nb_relations;
    }

    // 2. Initialiser le CSR
    if (g != NULL) destroy_graph(g);
    g = init_graph(n, n_edges);

    if (!tas_rank_ch) tas_rank_ch = malloc(n * sizeof(int));
    if (!tas_contracte) tas_contracte = calloc(n, sizeof(int));

    // 3. Copier et trier les noeuds
    for (int i = 0; i < n; i++) {
        g->nodes[i].id = graph[i]->id;
        g->nodes[i].x = graph[i]->x;
        g->nodes[i].y = graph[i]->y;
    }
    qsort(g->nodes, n, sizeof(CSR_node), compare_nodes);

    // 4. Copier les arêtes et les rangs CH
    int current_offset = 0;
    for (int i = 0; i < n; i++) {
        g->offsets[i] = current_offset;

        int dyn_idx = switch_id(g->nodes[i].id);
        if(dyn_idx == -1) continue;

        // On récupère le rank qui a été calculé par tas_affect_rank()
        tas_rank_ch[i] = graph[dyn_idx]->rank;

        for (int j = 0; j < graph[dyn_idx]->nb_relations; j++) {
            g->all_edges[current_offset].end_id = graph[dyn_idx]->childs[j].end_id;
            g->all_edges[current_offset].distance = graph[dyn_idx]->childs[j].distance;
            current_offset++;
        }
    }
    g->offsets[n] = current_offset;

    printf("[INFO] Conversion CSR terminee (%d noeuds, %d aretes).\n", n, n_edges);
}