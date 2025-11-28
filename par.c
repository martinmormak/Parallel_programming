#include "common.h"
#include "nodes.h"
#include "mirror.h"

typedef struct {
    uint64_t *cubes;
    size_t start;
    size_t end;
} ThreadArgs;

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

void *worker(void *arg) {
    ThreadArgs *args = (ThreadArgs*)arg;

    for (size_t i = args->start; i < args->end; i++) {
        if (args->cubes[i] > 0) {
            perform_calculation(args->cubes[i]);
        }
    }

    return NULL;
}

void run_parallel(uint64_t *cubes, size_t cube_count, int thread_count)
{
    // run the first iteration sequentially
    if (cube_count > 0)
        search_tree(cubes[0]);

    pthread_t threads[thread_count];
    ThreadArgs args[thread_count];

    size_t work_size = cube_count - 1;  // exclude index 0
    size_t chunk = work_size / thread_count;

    for (int t = 0; t < thread_count; t++) {

        args[t].cubes = cubes;

        args[t].start = 1 + t * chunk;

        if (t == thread_count - 1) {
            args[t].end = cube_count; // last thread → take overflow
        } else {
            args[t].end = 1 + (t + 1) * chunk;
        }

        pthread_create(&threads[t], NULL, worker, &args[t]);
    }

    // wait for all threads
    for (int t = 0; t < thread_count; t++) {
        pthread_join(threads[t], NULL);
    }
}

int main () {

    printf("PAR: reading c8.raw (1024x1024x64)\n");
    uint8_t *data = read_data("c8.raw");
    
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    printf("PAR: thresholding (>%d)\n", THRESHOLD);
    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));

    if(!cubes){
        free(data);
        exit_with_error("Error while allocating space for treshold data");
    }
    
    pack_threshold_msb_cubes2(data, cubes);
    free(data);

    size_t cube_count = W / BW * H / BH * D / BD;

    run_parallel(cubes, cube_count, 1);

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAR: compute time = %.6f s\n", elapsed);

    printf("FREED NODES: %zu\n", free_tree(root));
    
    free(cubes);
    return 0;
}