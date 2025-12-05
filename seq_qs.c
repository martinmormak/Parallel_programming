#include "header_files/common.h"
#include "header_files/quicksort.h"
#include <stdbool.h>

int main () {

    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    uint64_t *count =  calloc(W / BW * H / BH * D / BD , sizeof(uint64_t));

    prepare_data(cubes);

    size_t cube_count = W / BW * H / BH * D / BD;

    struct timespec t0, t1;
    
    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    quicksort(cubes, 0, cube_count);
    printf("after quick\n");
    count_unique(cubes, cube_count, count);
    add_dupes(cubes, count);
    
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAIRS FOUND: %zu\n", get_pair_count(count, cube_count));
    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(cubes);

    return 0;
}