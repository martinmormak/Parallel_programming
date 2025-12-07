#include "header_files/common.h"
#include "header_files/nodes.h"
#include "header_files/quicksort.h"
#include "header_files/print.h"

#include <stdbool.h>
#include <inttypes.h>

void perform_calculation(uint64_t cube){

    bool found_copy =
    search_tree_with_mirror(mirror_x(cube))   ||
    search_tree_with_mirror(mirror_y(cube))   ||
    search_tree_with_mirror(mirror_z(cube))   ||
    search_tree_with_mirror(mirror_xy(cube))  ||
    search_tree_with_mirror(mirror_xz(cube))  ||
    search_tree_with_mirror(mirror_yz(cube))  ||
    search_tree_with_mirror(mirror_xyz(cube));
    
    if (!found_copy) search_tree(cube);
}

int tester = 597;
void do_seq(){
    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    
    size_t original_cube_count = W / BW * H / BH * D / BD;
    size_t cube_count = prepare_data(cubes);
    int test_idx = tester;

    struct timespec t0, t1;
    size_t cube_idx;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    search_tree(cubes[0]);
    for (cube_idx = 1; cube_idx < test_idx; cube_idx++) {
        perform_calculation(cubes[cube_idx]);
    }
    
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));
    printf("FREED NODES: %zu\n", free_tree(root));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);
}

void do_seq_qs(){
    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    uint64_t *occurance_counter =  calloc(W / BW * H / BH * D / BD , sizeof(uint64_t));

    size_t original_cube_count = W / BW * H / BH * D / BD;
    size_t cube_count =  prepare_data(cubes);
    int test_idx = tester;

    struct timespec t0, t1;
    printf("%" PRIu64 "\n", mirror_x(cubes[596]));
    print_cube_side_by_side(mirror_x(cubes[596]),-1);

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    quicksort(cubes, 0, test_idx - 1) ;
    
    for (size_t i = 0; i < test_idx; i++)
    {
        printf("%" PRIu64 "\n", cubes[i]);
        print_cube_side_by_side(cubes[i],i);
    }
    
    test_idx = count_unique(cubes, test_idx, occurance_counter);
    
    for (size_t i = 0; i < test_idx; i++)
    {
        printf("CU %" PRIu64 "\n", cubes[i]);
       // print_cube_side_by_side(cubes[i],i);
        printf("%lld\n", occurance_counter[i]);
    }

  

    printf("TEST IDX %" PRIu64 "\n", test_idx);
    add_dupes(cubes, occurance_counter, test_idx);

    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAIRS FOUND: %zu\n", get_pair_count(occurance_counter, test_idx));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);
}


int main () {

    do_seq();
    do_seq_qs();
   

    return 0;
}