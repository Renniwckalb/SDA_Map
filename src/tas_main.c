#include "global_var.h"

#include "algo_dji_tas.h"
#include "a_star_tas.h"
#include "alt_tas.h"
#include "alt.h"
#include "a_star.h"
//#include "ch_tas.h"
#include "tas.h"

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
        free_star();
        printf("======================\n");
        
        //Tas A star alt
        run_tas_pre();
        start = clock();
        run_tas_alt_algo(start_id, end_id);
        end = clock();
        add_timer("Tas A star alternative", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_alt();
        printf("======================\n");

        //Tas CH
       /* start = clock();
        run_tas_ch(start_id, end_id);
        end = clock();
        add_timer("CH", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_tas_ch();
        printf("======================\n");*/
    }
    
    free_var();
    
    /*
    * Partie Structure CSR
    */

    // Initialisation des variables globaux
    init_CSR_var("villetaneuse");

    for(int i = 0; i<nb_key; i++){
        long int start_id = key_tab[i][0];
        long int end_id = key_tab[i][1];

        // Tas Djikstra CSR
        start = clock();
        CSR_run_tas_djikstra(start_id, end_id);
        end = clock();
        add_timer("tas CSR Djikstra", start, end, start_id, end_id, nb_visited());
        reset_var();
        printf("======================\n");
        
        // Tas A star CSR
        start = clock();
        CSR_run_tas_astar_algo(start_id, end_id);
        end = clock();
        add_timer("Tas A star CSR", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_star();
        printf("======================\n");
        
        // Tas A star alt CSR
        CSR_run_tas_pre();
        start = clock();
        CSR_run_tas_alt_algo(start_id, end_id);
        end = clock();
        printf("%d\n", nb_visited());
        add_timer("A star alternative CSR", start, end, start_id, end_id, nb_visited());
        reset_var();
        free_tas_alt();
        printf("======================\n");

        //Tas CH
       /* start = clock();
        run_ch(start_id, end_id);
        end = clock();
        add_timer("CH", start, end, start_id, end_id, nb_visited());
        printf("%d\n", nb_visited());
        reset_var();
        free_ch();
        printf("======================\n");*/
    }

    afficher_timer();
    export_timer_csv("recap/benchmark.csv");
    
    free_timer_stack();
    free_key_tab(nb_key);
    free_var();
    return 0;
}