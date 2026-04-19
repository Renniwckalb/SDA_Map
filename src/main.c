#include "node.h"
#include "tab.h"
#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"
#include "global_var.h"

int main(){
    node** tab = parse("villetaneuse");
    if (tab == NULL) {
        printf("ERREUR : fichiers introuvables\n");
        return 1;
    }
    //afficher_tab(tab);
    destroy_tab(tab);
    //initialisation et allocation de mémoire
    run_global_var();
    //lancement des algos
    //djikstra
    run_dji_algo(347347011,347347257);
    //libération de la mémoire
    free_var();
    printf("======================\n");
    //initialisation et allocation de mémoire
    run_global_var();
    //lancement des algos
    //a star
    run_astar_algo(347347011,347347257);
    //libération de la mémoire
    free_var();
    free_star();
    printf("======================\n");
    //initialisation et allocation de mémoire
    //printf("avant run var pour alt\n");
    run_global_var();
    //lancement des algos
    //a star alt
    run_alt_algo(347347011,347347257);
    //libération de la mémoire
    free_var();
    free_alt();
    //fonctionne
    return 0;
}