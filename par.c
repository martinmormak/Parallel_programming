#include "common.h"
#include "nodes.h"
#include "mirror.h"

#include <pthread.h>

typedef struct {
    uint64_t input;
    uint64_t (*mirror_func)(uint64_t);
    uint64_t output;
} mirror_task_t;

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

void* compute_mirror(void* arg) {
    mirror_task_t* task = (mirror_task_t*)arg;
    task->output = task->mirror_func(task->input);
    return NULL;
}

void perform_calculation(uint64_t cube, int num_threads){

    if (num_threads > num_mirrors) num_threads = num_mirrors;

    pthread_t threads[num_threads];
    mirror_task_t tasks[num_mirrors];

    for (int i = 0; i < num_mirrors; i++) {
        tasks[i].input = cube;
        tasks[i].mirror_func = mirror_funcs[i];
        tasks[i].output = 0;
    }

    typedef struct {
        mirror_task_t *tasks;
        int start_index;
        int end_index;
    } worker_args_t;

    void* worker_function(void* arg) {
        worker_args_t* args = (worker_args_t*)arg;
        for (int i = args->start_index; i < args->end_index; i++)
            args->tasks[i].output = args->tasks[i].mirror_func(args->tasks[i].input);
        return NULL;
    }

    worker_args_t worker_args[num_threads];
    int base = num_mirrors / num_threads;
    int rem = num_mirrors % num_threads;
    int idx = 0;
    for (int i = 0; i < num_threads; i++) {
        int count = base + (i < rem ? 1 : 0);
        worker_args[i].tasks = tasks;
        worker_args[i].start_index = idx;
        worker_args[i].end_index = idx + count;
        pthread_create(&threads[i], NULL, worker_function, &worker_args[i]);
        idx += count;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
  
    bool found_copy = false;

    for (int i = 0; i < num_mirrors; i++) {
        found_copy = found_copy || search_tree_with_mirror(tasks[i].output);
    }
    
    if (found_copy) search_tree_with_mirror(cube);
    else search_tree(cube);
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

    for (size_t cube_idx = 0; cube_idx < cube_count; cube_idx++) {
        
        if(cube_idx == 0) {
            search_tree(cubes[cube_idx]);
            continue;
        }

        if(cubes[cube_idx] > 0) perform_calculation(cubes[cube_idx], 8);
    }

    printf("PAIRS FOUND: %zu\n", get_duplicate_pairs(root));

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("PAR: compute time = %.6f s\n", elapsed);

    printf("FREED NODES: %zu\n", free_tree(root));
    
    free(cubes);
    return 0;
}