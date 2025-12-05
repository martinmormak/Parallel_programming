#include "header_files/common.h"
#include "header_files/nodes.h"
#include "header_files/mirror.h"
#include "header_files/threads.h"

#define MIRROR_COUNT   7

uint64_t t_cube;
bool found;
int counter;

void calc_mirror_x()  { 
    if (search_tree_with_mirror(mirror_x(t_cube)))
        found = true; 
}

void calc_mirror_y()  { 
    if (search_tree_with_mirror(mirror_y(t_cube)))
        found = true; 
}

void calc_mirror_z()  { 
    if (search_tree_with_mirror(mirror_z(t_cube)))
        found = true; 
}

void calc_mirror_xy() { 
    if (search_tree_with_mirror(mirror_xy(t_cube)))
        found = true; 
}

void calc_mirror_xz() { 
    if (search_tree_with_mirror(mirror_xz(t_cube)))
        found = true; 
}

void calc_mirror_yz() { 
    if (search_tree_with_mirror(mirror_yz(t_cube)))
        found = true; 
}

void calc_mirror_xyz() { 
    if (search_tree_with_mirror(mirror_xyz(t_cube)))
        found = true; 
}


void perform_calculation_par(uint64_t cube){
    t_cube = cube;

    threadpool_add((void*)calc_mirror_x,   NULL);
    threadpool_add((void*)calc_mirror_y,   NULL);
    threadpool_add((void*)calc_mirror_z,   NULL);
    threadpool_add((void*)calc_mirror_xy,  NULL);
    threadpool_add((void*)calc_mirror_xz,  NULL);
    threadpool_add((void*)calc_mirror_yz,  NULL);
    threadpool_add((void*)calc_mirror_xyz, NULL);

    while(!jobs_done);
    if (found) search_tree_with_mirror(t_cube);
    else search_tree(t_cube);
}


int main () {

    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    prepare_data(cubes);

    size_t cube_count = W / BW * H / BH * D / BD;

    struct timespec t0, t1;
    size_t cube_idx;
    
    threadpool_init(7); 

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    search_tree(cubes[0]);
    for (cube_idx = 221000; cube_idx < cube_count; cube_idx++) {
        found = false;
        jobs_done = false;
        if(cubes[cube_idx] > 0) perform_calculation_par(cubes[cube_idx]);
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));
    
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("SEQ: compute time = %.6f s\n", elapsed);

    printf("FREED NODES: %zu\n", free_tree(root));
    
    free(cubes);
    return 0;
}