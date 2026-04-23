#include "global_var.h"

#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"

int main(){
    // Variable a modifier pour les test
    long int start_id = 347347011;
    long int end_id = 347347257;
    char* name = "villetaneuse"; 

    /*
    * Partie Structure de base
    */
    init_timer_stack();
    // Initialisation des variables globaux
    run_global_var(name);
    
    // djikstra
    clock_t start = clock();
    run_dji_algo(start_id, end_id);
    clock_t end = clock();
    add_timer("Djikstra", start, end);
    printf("%d\n", nb_visited());
    reset_var();
    printf("======================\n");

    // A star
    start = clock();
    run_astar_algo(start_id, end_id);
    end = clock();
    add_timer("A star", start, end);
    printf("%d\n", nb_visited());
    reset_var();
    free_star();
    printf("======================\n");
    
    // A star alt
    start = clock();
    run_alt_algo(start_id, end_id);
    end = clock();
    add_timer("A star alternative", start, end);
    printf("%d\n", nb_visited());
    reset_var();
    free_alt();
    printf("======================\n");
    
    free_var();
    /*
    * Partie Structure CSR
    */

    // Initialisation des variables globaux
    init_CSR_var("villetaneuse");

    // Djikstra
    start = clock();
    CSR_run_djikstra(start_id, end_id);
    end = clock();
    add_timer("CSR Djikstra", start, end);
    printf("%d\n", nb_visited());
    reset_var();
    printf("======================\n");

    // A star
    start = clock();
    CSR_run_astar_algo(start_id, end_id);
    end = clock();
    add_timer("A star CSR", start, end);
    printf("%d\n", nb_visited());
    reset_var();
    free_star();
    printf("======================\n");

    // A star alt
    start = clock();
    CSR_run_alt_algo(start_id, end_id);
    end = clock();
    printf("%d\n", nb_visited());
    add_timer("A star alternative CSR", start, end);
    reset_var();
    free_alt();
    printf("======================\n");

    afficher_timer();
    free_timer_stack();
    free_var();
    return 0;
}