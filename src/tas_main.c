#include "global_var.h"

#include "algo_dji_tas.h"
#include "a_star_tas.h"
#include "alt_tas.h"
#include "ch_tas.h"
#include "tas.h"

int main(){
   // Variable a modifier pour les test
    char* name = "villetaneuse";
    int nb_key = 5;

    clock_t start = clock();
    clock_t end = clock();
    //Partie Structure de base
    
    // Initialisation des variables globaux
    init_timer_stack();
    run_global_var(name);
    init_key_tab(nb_key);

    tas_affect_rank();
    tas_contraction_graph();
    run_tas_pre();

    for(int i = 0; i<nb_key; i++){
        long int start_id = key_tab[i][0];
        long int end_id = key_tab[i][1];
        // Tas Djikstra
        start = clock();
        run_tas_dji_algo(start_id, end_id);
        end = clock();
        add_timer("Tas Djikstra", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        printf("======================\n");
        
        // Tas A star
        start = clock();
        run_tas_astar_algo(start_id, end_id);
        end = clock();
        add_timer("Tas A star", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_star();
        printf("======================\n");
        
        //Tas A star alt
        start = clock();
        run_tas_alt_algo(start_id, end_id);
        end = clock();
        add_timer("Tas A star alternative", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_fl();
        printf("======================\n");

        //Tas CH
        start = clock();
        tas_run_ch(start_id, end_id);
        end = clock();
        add_timer("Tas CH", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_ch();
        printf("======================\n");
    }
    free_tas_alt();
    reset_var();
    
    //Partie Structure CSR
    printf("---Partie Structure CSR---\n");
    // Initialisation des variables globaux
    //init_CSR_var("villetaneuse");

    //CSR_tas_affect_rank();
    //CSR_tas_contraction_graph();
    convert_dynamic_to_csr_tas();
    
    CSR_run_tas_pre();


    for(int i = 0; i<nb_key; i++){
        long int start_id = key_tab[i][0];
        long int end_id = key_tab[i][1];

        // Tas Djikstra CSR
        start = clock();
        CSR_run_tas_djikstra(start_id, end_id);
        end = clock();
        add_timer("Tas Djikstra CSR", start, end, start_id, end_id, nb_visited());
        reset_var();
        printf("======================\n");
        
        // Tas A star CSR
        start = clock();
        CSR_run_tas_astar_algo(start_id, end_id);
        end = clock();
        add_timer("Tas A star CSR", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_star();
        printf("======================\n");
        
        // Tas A star alt CSR
        start = clock();
        CSR_run_tas_alt_algo(start_id, end_id);
        end = clock();
        printf("%d\n", nb_visited());
        add_timer("Tas A star alternative CSR", start, end, start_id, end_id, nb_visited());
        reset_var();
        free_tas_fl();
        printf("======================\n");

        //Tas CH CSR
        start = clock();
        CSR_tas_run_ch(start_id, end_id);
        end = clock();
        add_timer("Tas CH CSR", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_ch();
        printf("======================\n");
    }

    afficher_timer();
    export_timer_csv("recap/benchmarktas.csv");
    
    free_timer_stack();
    free_key_tab(nb_key);
    free_tas_alt();
    tas_ch_free();
    free_var();
    return 0;
}