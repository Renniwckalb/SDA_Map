#include "node.h"
#include "tab.h"
#include "algo_dji.h"
#include "a_star.h"
#include "alt.h"

int main(){
    node** tab = parse("villetaneuse");
    afficher_tab(tab);
    destroy_tab(tab);

    return 0;
}