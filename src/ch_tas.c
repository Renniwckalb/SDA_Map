#include "global_var.h"
#include "ch_tas.h"
#include "tas.h"

// on va dooner un nombre de shorcut hypotetique ca achaque noeud ce qui va nous permettre de les classer
int tas_estimate_shortcuts(int v_idx)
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
// on va classer les noeuds en fonction de leur importance
void tas_affect_rank()
{
    int *importance = malloc(n * sizeof(int));
    int *order = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        if (graph[i] == NULL)
            continue;

        int deg = graph[i]->nb_relations;
        int shortcuts = tas_estimate_shortcuts(i);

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
// on va appliquer djikstra mais en va faire en sorte de
void tas_chemiin_CH(long int start_id, long int end_id, int forbidden)
{
    // initialisation
    int s_id = switch_id(start_id);
    int end_index = switch_id(end_id);
    for (int i = 0; i < n; i++)
    {
        distances[i] = INFINITY;
        chemin[i] = -1;
        visited[i] = 0;
    }
    distances[s_id] = 0;

    heap *h = create_heap(n);
    ajouter_un(h, s_id, 0.0f);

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
de relation entre c'est noeud
*/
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

                    // witness search : dijkstra u->w en interdisant j
                    tas_chemiin_CH(graph[u_idx]->id, graph[w_idx]->id, j);

                    // si pas de chemin alternatif plus court -> raccourci necessaire
                    if (distances[w_idx] > dist_via_v)
                    {
                        tas_add_shortcut(u_idx, w_idx, dist_via_v);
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
    int s_id = switch_id(start_id);
    for (int i = 0; i < n; i++)
    {
        distances[i] = INFINITY;
        chemin[i] = -1;
        visited[i] = 0;
    }
    distances[s_id] = 0;

    heap *h = create_heap(n);
    ajouter_un(h, s_id, 0.0f);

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

void tas_reconstruire_chemin(int jonction, long int start, long int *ch_forward, long int *ch_backward)
{
    // --- MOITIE 1 : start -> jonction via ch_forward ---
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

// -------------------------------------------------------
// run_ch()
// Fonction principale CH :
// 1. forward  depuis start
// 2. backward depuis end
// 3. jonction = noeud qui minimise dist_forward + dist_backward
// 4. affichage distance + chemin
// -------------------------------------------------------
void run_tas_ch(long int start, long int end)
{
    float *dist_forward = malloc(n * sizeof(float));
    float *dist_backward = malloc(n * sizeof(float));
    long int *ch_forward = malloc(n * sizeof(long int));
    long int *ch_backward = malloc(n * sizeof(long int));

    // FORWARD depuis start
    tas_recherche_up(start);
    for (int i = 0; i < n; i++)
    {
        dist_forward[i] = distances[i];
        ch_forward[i] = chemin[i];
    }

    // BACKWARD depuis end (meme logique, montee vers rangs superieurs)
    tas_recherche_up(end);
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
        printf("CH :\n");
        printf("Distance totale : %.2f\n", meilleur);
        printf("Noeud jonction  : %ld (rank %d)\n",
        graph[jonction]->id, graph[jonction]->rank);
        printf("Itineraire : ");
        tas_reconstruire_chemin(jonction, start, ch_forward, ch_backward);
    }
}
void free_tas_ch(){
    free(dist_forward);
    free(dist_backward);
    free(ch_forward);
    free(ch_backward);
}

/*
    * Partie Structure CSR
    */


/*int main()
{
    clock_t pretrai = clock();
    long int start = 303919596;
    long int end = 347347257;
    run_global_var();
    affect_rank();
    contraction_graph();
    afficher_contractes();
    clock_t pret_fin = clock();

    double temps = ((double)(pret_fin - pretrai)) / CLOCKS_PER_SEC;

    printf("le pretraitement est %f", temps);

    clock_t run = clock();
    run_ch(start, end);
    clock_t run_fin = clock();
    double temps2 = ((double)(run_fin - run)) / CLOCKS_PER_SEC;
    printf("l'algo se lance en %f", temps2);
    return 0;
}*/