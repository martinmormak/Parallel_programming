#include "header_files/common.h"
#include "header_files/quicksort.h"
#include <stdbool.h>

int main () {

    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    uint64_t *occurance_counter =  calloc(W / BW * H / BH * D / BD , sizeof(uint64_t));

    size_t original_cube_count = W / BW * H / BH * D / BD;
    size_t cube_count =  prepare_data(cubes);

    struct timespec t0, t1;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    quicksort(cubes, 0, cube_count - 1);
    uint64_t new_count = count_unique(cubes, cube_count, occurance_counter);
    add_dupes(cubes, occurance_counter, new_count);
    
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    size_t zero_cubes = original_cube_count - cube_count;
    printf("PAIRS FOUND: %zu\n", get_pair_count(occurance_counter, new_count) + (zero_cubes * (zero_cubes - 1)));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);

    return 0;
}
