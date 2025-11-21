#include "common.h"
#include "mirror.h"

int main () {

    printf("PAR: reading c8.raw (1024x1024x64)\n");
    uint8_t *data = read_data("c8.raw");

    printf("PAR: thresholding (>%d)\n", THRESHOLD);
    uint64_t *cubes = (uint64_t *)malloc(W * H * sizeof(uint64_t));

    if(!cubes){
        free(data);
        exit_with_error("Error while allocating space for treshold data");
    } 
    
    separate_to_cubes(data, cubes);
    free(data);

    size_t nblocks = (size_t)NX * NY * NZ;
    printf("PAR: total blocks: %zu (grid %d x %d x %d)\n", nblocks, NX, NY, NZ);

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAR: compute time = %.6f s\n", elapsed);

    free(cubes);
    return 0;
}