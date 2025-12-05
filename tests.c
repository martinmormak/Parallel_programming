#include "header_files/common.h"
#include "header_files/nodes.h"
#include "header_files/mirror.h"
#include "header_files/hashtable.h"
#include "header_files/print.h"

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
    

    size_t cube_count = W / BW * H / BH * D / BD;

    // --- TESTING: 4 random 4x4x4 voxel cubes ---
    // (one 64-bit integer per cube)
    cubes[0] = 0b1011000110100011101100011010001110110001101000111011000110100011ULL;
    cubes[1] = 0b0101110010010111010000101100111101110001110010111000010110011100ULL;
    cubes[2] = 0b1110000100110101100011001110000100110101100011001110000100110101ULL;
    cubes[3] = 0b0001101110100011011110000110001101111000011000110111100001100011ULL;
    cubes[4] = 0x0200008000000001ULL;  // base

    int mir_idx = 5;
    // cube 5 = X mirror of cube 4
    cubes[mir_idx++]  = 0x0400001000000008ULL;

    // cube 6 = Y mirror of cube 4
    cubes[mir_idx++]  = 0x0020080000001000ULL;

    // cube 7 = Z mirror of cube 4
    cubes[mir_idx++]  = 0x0001000000800200ULL;

    // cube 8 = XY mirror of cube 4
    cubes[mir_idx++]  = mirror_x(mirror_y(cubes[4]));

    // cube 9 = XZ mirror of cube 4
    cubes[mir_idx++]  = mirror_x(mirror_z(cubes[4]));

    // cube 10 = YZ mirror of cube 4
    cubes[mir_idx++] = mirror_z(mirror_y(cubes[4]));

    // cube 11 = XYZ mirror of cube 4
    cubes[mir_idx++] = mirror_x(mirror_z(mirror_y(cubes[4])));

    // --- TESTING OVERRIDE: only 10 cubes are non-zero ---
    for (size_t i = mir_idx; i < cube_count; i++) {
            cubes[i] = 0;
    }
    // -----------------------------------------------

    struct timespec t0, t1;
    size_t cube_idx;
    
    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    search_tree(cubes[0]);
    for (cube_idx = 1; cube_idx < cube_count; cube_idx++) {
        if(cubes[cube_idx] > 0){
            perform_calculation(cubes[cube_idx]);
            print_cube_side_by_side(cubes[cube_idx], cube_idx);
        }

    }
    
    count_occurrences(cubes, cube_count);
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));
    printf("FREED NODES: %zu\n", free_tree(root));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);

    return 0;
}