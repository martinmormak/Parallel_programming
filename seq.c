#include "header_files/common.h"
#include "header_files/nodes.h"
#include "header_files/mirror.h"
#include "header_files/hashtable.h"

void perform_calculation(uint64_t cube){

    bool found_copy =
    search_tree_with_mirror(mirror_x(cube))   ||
    search_tree_with_mirror(mirror_y(cube))   ||
    search_tree_with_mirror(mirror_z(cube))   ||
    search_tree_with_mirror(mirror_xy(cube))  ||
    search_tree_with_mirror(mirror_xz(cube))  ||
    search_tree_with_mirror(mirror_yz(cube))  ||
    search_tree_with_mirror(mirror_xyz(cube));
    
    if (found_copy) search_tree_with_mirror(cube);
    else search_tree(cube);
}


int main () {

    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    
    size_t original_cube_count = W / BW * H / BH * D / BD;
    size_t cube_count = prepare_data(cubes);

    struct timespec t0, t1;
    size_t cube_idx;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    search_tree(cubes[0]);
    for (cube_idx = 1; cube_idx < cube_count; cube_idx++) {
        perform_calculation(cubes[cube_idx]);
    }
    
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    size_t zero_cubes = original_cube_count - cube_count;
    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root) + (zero_cubes * (zero_cubes - 1)));
    printf("FREED NODES: %zu\n", free_tree(root));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);

    return 0;
}