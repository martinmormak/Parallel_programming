#include "common.h"
#include "nodes.h"
#include "mirror.h"

void print_cube(uint64_t cube) {
    for (int z = 0; z < BD; z++) {
        printf("Layer z = %d\n", z);

        for (int y = 0; y < BH; y++) {
            for (int x = 0; x < BW; x++) {

                int bit_index = z * 16 + y * 4 + x;
                int bit = (cube >> bit_index) & 1;

                printf("%d ", bit);
            }
            printf("\n");
        }
        printf("\n");
    }
}

void print_cubes(uint64_t *cubes) {
    for (size_t y = 0; y < H; y++) {
        for (size_t x = 0; x < W; x++) {
            size_t index = y * W + x;
            if(cubes[index] > 0) {
                printf("[%zu,%zu] = 0x%016llx\n",
                   x, y,
                   (unsigned long long)cubes[index]);
            }
        }
    }
}

void perform_calculation(uint64_t cube){
  
    bool found_copy = false;

    found_copy = found_copy || search_tree_with_mirror(mirror_x(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_y(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_z(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_xy(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_xz(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_yz(cube));
    found_copy = found_copy || search_tree_with_mirror(mirror_xyz(cube));
    
    if (found_copy) search_tree_with_mirror(cube);
    else search_tree(cube);
}


int main () {

    printf("SEQ: reading c8.raw (1024x1024x64)\n");
    uint8_t *data = read_data("c8.raw");
    
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    printf("SEQ: thresholding (>%d)\n", THRESHOLD);
    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));

    if(!cubes){
        free(data);
        exit_with_error("Error while allocating space for treshold data");
    }
    
    pack_threshold_msb_cubes2(data, cubes);
    free(data);

    size_t cube_count = W / BW * H / BH * D / BD;

    for (size_t cube_idx = 0; cube_idx < cube_count; cube_idx++) {
        
        if(cube_idx == 0) {
            search_tree(cubes[cube_idx]);
            continue;
        }

        if(cubes[cube_idx] > 0) perform_calculation(cubes[cube_idx]);
    }

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("SEQ: compute time = %.6f s\n", elapsed);

    printf("FREED NODES: %zu\n", free_tree(root));
    
    free(cubes);
    return 0;
}