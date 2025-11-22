#include "common.h"
#include "nodes.h"
#include "mirror.h"
#include "tree.h"

void print_cube(uint64_t cube) {
    for (int z = 0; z < 4; z++) {
        printf("Layer z = %d\n", z);

        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {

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

int main () {

    printf("SEQ: reading c8.raw (1024x1024x64)\n");
    uint8_t *data = read_data("c8.raw");
    
    printf("SEQ: thresholding (>%d)\n", THRESHOLD);
    uint64_t *cubes = (uint64_t *)malloc(W * H * sizeof(uint64_t));

    if(!cubes){
        free(data);
        exit_with_error("Error while allocating space for treshold data");
    }

    Node *tree_root = NULL;
    
    pack_threshold_msb_cubes(data, cubes);
    free(data);

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    
    for (size_t y = 0; y < H; y++) {
        for (size_t x = 0; x < W; x++) {
            size_t index = y * W + x;
            if(cubes[index] > 0) {
                printf("%ld\n",cubes[index]);
                print_cube(cubes[index]);
                search(cubes[index]);
                tree_root = add_node(tree_root,cubes[index]);
                printf("\n\n");
            }
        }
    }

    printf("%zu\n", get_duplicate_pairs(root));
    printf("%zu\n", get_duplicate_pairs(tree_root));

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);
    return 0;
}