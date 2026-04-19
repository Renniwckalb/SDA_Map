#include "node.h"
#include "tab.h"
#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"
#include "global_var.h"

int main(){
    node** tab = parse("villetaneuse");
    afficher_tab(tab);
    destroy_tab(tab);
    ong int start, end;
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

    run_dji_algo(347347011,347347257);
    run_astar_algo(347347011,347347257);
    run_alt_algo(347347011,347347257);

    return 0;
}