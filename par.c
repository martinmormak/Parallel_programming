#include "header_files/common.h"
#include "header_files/quicksort.h"
#include "header_files/threads.h"
#include <stdbool.h>

#define MIRROR_COUNT 7
#define THREADS_COUNT 8

uint64_t t_cube;
bool found;
int counter;

typedef struct {
    uint64_t *arr;
    long left;
    long right;
} sort_task_t;

static void sort_func(void *arg) {
    sort_task_t *t = arg;
    quicksort(t->arr, t->left, t->right);
    free(t);
}

void quicksort_parallel(uint64_t *arr, long left, long right) {
    if (left >= right) return;

    size_t pivot_index = partition(arr, left, right);

    sort_task_t *task = malloc(sizeof(sort_task_t));
    task->arr = arr;

    if (pivot_index - left < right - pivot_index) {
        quicksort_parallel(arr, left, pivot_index - 1);
        task->left = pivot_index + 1;
        task->right = right;
    } else {
        quicksort_parallel(arr, pivot_index + 1, right);
        task->left = left;
        task->right = pivot_index - 1;
    }

    threadpool_add(sort_func, task);
}

int main () {

    uint64_t *cubes = (uint64_t *)malloc(W / BW * H / BH * D / BD * sizeof(uint64_t));
    uint64_t *occurance_counter =  calloc(W / BW * H / BH * D / BD , sizeof(uint64_t));

    size_t original_cube_count = W / BW * H / BH * D / BD;
    size_t cube_count =  prepare_data(cubes);

    struct timespec t0, t1;
    
    threadpool_init(THREADS_COUNT); 

    clock_gettime(CLOCK_MONOTONIC, &t0);
    
    quicksort_parallel(cubes, 0, cube_count - 1);
    while(active_jobs > 0);

    uint64_t new_count = count_unique(cubes, cube_count, occurance_counter);
    add_dupes(cubes, occurance_counter, new_count);
    
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    size_t zero_cubes = original_cube_count - cube_count;
    printf("PAIRS FOUND: %zu\n", get_pair_count(occurance_counter, new_count) + (zero_cubes * (zero_cubes - 1)));
    printf("PAR: compute time = %.6f s\n", elapsed);

    free(cubes);
    return 0;
}