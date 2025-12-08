#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include "header_files/common.h"
#include "header_files/quicksort.h"

#define MIRROR_COUNT 7

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    uint64_t *cubes = NULL;
    uint64_t *occurrence_counter = NULL;

    size_t total_count = W / BW * H / BH * D / BD;
    size_t cube_count = 0;

    if (rank == 0) {
        cubes = (uint64_t *)malloc(total_count * sizeof(uint64_t));
        occurrence_counter = calloc(total_count, sizeof(uint64_t));
        cube_count = prepare_data(cubes);
    }

    MPI_Bcast(&cube_count, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);

    size_t local_count = cube_count / size + (rank < cube_count % size ? 1 : 0);
    uint64_t *local_cubes = malloc(local_count * sizeof(uint64_t));
    int *sendcounts = malloc(size * sizeof(int));
    int *displs = malloc(size * sizeof(int));

    if (rank == 0) {
        size_t offset = 0;
        for (int i = 0; i < size; i++) {
            sendcounts[i] = cube_count / size + (i < cube_count % size ? 1 : 0);
            displs[i] = offset;
            offset += sendcounts[i];
        }
    }

    MPI_Scatterv(cubes, sendcounts, displs, MPI_UINT64_T,
                 local_cubes, local_count, MPI_UINT64_T,
                 0, MPI_COMM_WORLD);

    struct timespec t0, t1;
    if (rank == 0) clock_gettime(CLOCK_MONOTONIC, &t0);

    quicksort(local_cubes, 0, local_count - 1);

    MPI_Gatherv(local_cubes, local_count, MPI_UINT64_T,
                cubes, sendcounts, displs, MPI_UINT64_T,
                0, MPI_COMM_WORLD);

    if (rank == 0) {
        quicksort(cubes, 0, cube_count - 1);
        uint64_t new_count = count_unique(cubes, cube_count, occurrence_counter);
        add_dupes(cubes, occurrence_counter, new_count);

        clock_gettime(CLOCK_MONOTONIC, &t1);
        double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);
        size_t zero_cubes = total_count - cube_count;

        printf("PAIRS FOUND: %zu\n", get_pair_count(occurrence_counter, new_count) + (zero_cubes * (zero_cubes - 1)));
        printf("MPI: compute time = %.6f s\n", elapsed);

        free(cubes);
        free(occurrence_counter);
        free(sendcounts);
        free(displs);
    }

    free(local_cubes);
    MPI_Finalize();
    return 0;
}
