#include "node.h"
#include "tab.h"
#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"
#include "global_var.h"

int main(){
    long int start_id = 347347011;
    long int end_id = 347347257;
    char* name = "villetaneuse";  
    run_global_var(name);
    //djikstra
    run_dji_algo(start_id,end_id);
    //libération de la mémoire
    printf("======================\n");
    //a star
    run_astar_algo(start_id,end_id);
    //libération de la mémoire
    free_star();
    printf("======================\n");
    //lancement des algos
    //a star alt
    run_alt_algo(start_id,end_id);
    //libération de la mémoire
    free_alt();
    //fonctionne
    free_var();

    printf("======================\n");
    printf("CSR\n");
    init_CSR_var("villetaneuse");
    CSR_run_dji_algo(start_id, end_id);
    free_CSR_var();
    return 0;
}