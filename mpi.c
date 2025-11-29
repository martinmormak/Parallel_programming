#include "common.h"
#include "nodes.h"
#include "mirror.h"

#include <mpi.h>

uint64_t (*mirror_funcs[])(uint64_t) = {
    mirror_x,
    mirror_y,
    mirror_z,
    mirror_xy,
    mirror_xz,
    mirror_yz,
    mirror_xyz
};

int num_mirrors = sizeof(mirror_funcs) / sizeof(mirror_funcs[0]);


/* ---------------------------------------------------------
   Pomocné výpisové funkcie (nezmenené)
--------------------------------------------------------- */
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


/* ---------------------------------------------------------
   Hlavná MPI paralelná verzia mirror výpočtov
--------------------------------------------------------- */
void perform_calculation_mpi(uint64_t cube, int rank, int size)
{
    /* Rozdelenie mirror funkcií medzi MPI procesy */
    int base = num_mirrors / size;
    int rem  = num_mirrors % size;

    int start = rank * base + (rank < rem ? rank : rem);
    int count = base + (rank < rem ? 1 : 0);
    int end   = start + count;

    uint64_t local_results[num_mirrors];
    for (int i = 0; i < num_mirrors; i++)
        local_results[i] = 0;

    /* Každý proces počíta len svoj rozsah mirror funkcií */
    for (int i = start; i < end; i++) {
        local_results[i] = mirror_funcs[i](cube);
    }

    /* Zber výsledkov u rank 0 */
    uint64_t all_results[num_mirrors];
    MPI_Reduce(local_results, all_results, num_mirrors,
               MPI_UNSIGNED_LONG_LONG, MPI_BOR, 0, MPI_COMM_WORLD);

    /* Rank 0 pracuje presne ako pôvodná sekvenčná verzia */
    if (rank == 0) {

        bool found_copy = false;

        for (int i = 0; i < num_mirrors; i++) {
            if (all_results[i] > 0)
                found_copy = found_copy || search_tree_with_mirror(all_results[i]);
        }

        if (found_copy)
            search_tree_with_mirror(cube);
        else
            search_tree(cube);
    }
}


/* ---------------------------------------------------------
   HLAVNÝ PROGRAM MPI
--------------------------------------------------------- */
int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    uint8_t *data = NULL;
    uint64_t *cubes = NULL;
    size_t cube_count = 0;

    struct timespec t0, t1;

    if (rank == 0) {
        printf("MPI: reading c8.raw (1024x1024x64)\n");
        data = read_data("c8.raw");

        clock_gettime(CLOCK_MONOTONIC, &t0);

        printf("MPI: thresholding (>%d)\n", THRESHOLD);

        cube_count = W/BW * H/BH * D/BD;
        cubes = malloc(cube_count * sizeof(uint64_t));

        if (!cubes) {
            free(data);
            exit_with_error("Error allocating cubes");
        }

        pack_threshold_msb_cubes2(data, cubes);
        free(data);
    }

    /* Broadcast cube_count všetkým procesom */
    MPI_Bcast(&cube_count, 1, MPI_UNSIGNED_LONG_LONG, 0, MPI_COMM_WORLD);

    /* Alokácia pre všetkých */
    if (rank != 0) {
        cubes = malloc(cube_count * sizeof(uint64_t));
    }

    /* Distribúcia všetkých cubes všetkým procesom */
    MPI_Bcast(cubes, cube_count, MPI_UNSIGNED_LONG_LONG, 0, MPI_COMM_WORLD);


    /* Hlavné spracovanie (len rank 0 zapisuje do stromu) */
    for (size_t cube_idx = 0; cube_idx < cube_count; cube_idx++) {

        uint64_t cube = cubes[cube_idx];

        if (rank == 0 && cube_idx == 0) {
            search_tree(cube);
            continue;
        }

        if (cube > 0) {
            perform_calculation_mpi(cube, rank, size);
        }
    }

    if (rank == 0) {
        printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));

        clock_gettime(CLOCK_MONOTONIC, &t1);
        double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

        printf("MPI: compute time = %.6f s\n", elapsed);

        printf("FREED NODES: %zu\n", free_tree(root));
    }

    free(cubes);
    MPI_Finalize();
    return 0;
}
