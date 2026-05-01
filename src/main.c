#include "global_var.h"

#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"
#include "ch.h"

int main(){
    // Variable a modifier pour les test
    char* name = "villetaneuse";
    int nb_key = 5;

    clock_t start = clock();
    clock_t end = clock();
    /*
    * Partie Structure de base
    */
    // Initialisation des variables globaux
    init_timer_stack();
    run_global_var(name);
    init_key_tab(nb_key);

    affect_rank();
    contraction_graph();
    run_pre();

    for(int i = 0; i<nb_key; i++){
        long int start_id = key_tab[i][0];
        long int end_id = key_tab[i][1];
        
        // Djikstra
        start = clock();
        run_dji_algo(start_id, end_id);
        end = clock();
        add_timer("Djikstra", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        printf("======================\n");
        
        // A star
        start = clock();
        run_astar_algo(start_id, end_id);
        end = clock();
        add_timer("A star", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_star();
        printf("======================\n");
        
        // A star alt
        start = clock();
        run_alt_algo(start_id, end_id);
        end = clock();
        add_timer("A star alternative", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_fl();
        printf("======================\n");

        //CH
        start = clock();
        run_ch(start_id, end_id);
        end = clock();
        add_timer("CH", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_ch();
        fflush(stdout);
        printf("======================\n");
    }
    free_alt();
    free_var();

    /*
    * Partie Structure CSR
    */

    printf("--- PARTIE CSR ---\n");
    // Initialisation des variables globaux
    init_CSR_var(name);

    CSR_affect_rank();
    CSR_contraction_graph();
    printf("test4\n");
    CSR_run_pre();
    printf("test5\n");


    for(int i = 0; i<nb_key; i++){
        printf("fait5");
        long int start_id = key_tab[i][0];
        long int end_id = key_tab[i][1];

        // Djikstra CSR
        start = clock();
        CSR_run_djikstra(start_id, end_id);
        end = clock();
        add_timer("CSR Djikstra", start, end, start_id, end_id, nb_visited());
        reset_var();
        printf("======================\n");
        
        // A star CSR
        start = clock();
        CSR_run_astar_algo(start_id, end_id);
        end = clock();
        add_timer("A star CSR", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_star();
        printf("======================\n");
        
        // A star alt CSR
        start = clock();
        CSR_run_alt_algo(start_id, end_id);
        end = clock();
        printf("%d\n", nb_visited());
        add_timer("A star alternative CSR", start, end, start_id, end_id, nb_visited());
        reset_var();
        free_fl();
        printf("======================\n");

        //CH CSR
        start = clock();
        CSR_run_ch(start_id, end_id);
        end = clock();
        add_timer("CH CSR", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        CSR_free_ch();
        printf("======================\n");
    }

    afficher_timer();
    export_timer_csv("recap/benchmark.csv");

    free_timer_stack();
    free_key_tab(nb_key);
    free_alt();
    CSR_full_cleanup_ch();
    free_var();
    return 0;
}