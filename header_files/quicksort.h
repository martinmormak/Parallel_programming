#include <stdint.h>
#include <stdio.h>
#include "mirror.h"

void swap(uint64_t *a, uint64_t *b) {
    uint64_t tmp = *a;
    *a = *b;
    *b = tmp;
}

size_t partition(uint64_t array[], size_t low, size_t high) {
    uint64_t pivot = array[high];
    size_t i = low;

    for (size_t j = low; j < high; j++) {
        if (array[j] < pivot) {
            swap(&array[i], &array[j]);
            i++;
        }
    }
    swap(&array[i], &array[high]);
    return i;
}

void quicksort(uint64_t array[], size_t low, size_t high) {
    while (low < high) {

        size_t pivot_index = partition(array, low, high);

        // Recursively sort the smaller side
        if (pivot_index - low < high - pivot_index) {
            if (pivot_index > 0)
                quicksort(array, low, pivot_index - 1);
            low = pivot_index + 1;  // Tail recursion eliminated
        } else {
            quicksort(array, pivot_index + 1, high);
            if (pivot_index > 0)
                high = pivot_index - 1;  // Tail recursion eliminated
            else
                break;
        }
    }
}

void count_unique(uint64_t array[], size_t n, uint64_t counts[]){
    printf("count\n");

    if (n == 0) return;

    uint64_t current_value = array[0];
    size_t count = 1;
    size_t out_i = 0;

    for (size_t i = 1; i < n; i++) {
        if (array[i] == current_value) count++; 
        else {
            array[out_i] = current_value;
            counts[out_i] = count;
            out_i++;

            current_value = array[i];
            count = 1;
        }
    }

    array[out_i] = current_value;
    counts[out_i] = count;
    out_i++;

    for (size_t i = out_i; i < n; i++) {
        counts[i] = 0;
    }
}


int has_pair(uint64_t cube, uint64_t cubes[], uint64_t counts[], size_t start) {
    uint64_t temp;
    printf("pair\n");

    // X mirror
    temp = mirror_x(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break; // optimization: no need to check further
    }

    // Y mirror
    temp = mirror_y(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    // Z mirror
    temp = mirror_z(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    // XY mirror
    temp = mirror_xy(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    // XZ mirror
    temp = mirror_xz(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    // YZ mirror
    temp = mirror_yz(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    // XYZ mirror
    temp = mirror_xyz(cube);
    for (size_t i = start; counts[i] > 0; i++) {
        if (cubes[i] == temp) return i;
        if (cubes[i] > temp) break;
    }

    return -1;
}

void add_dupes(uint64_t cubes[], uint64_t counts[]){

    for (size_t cube_idx = 0; counts[cube_idx] > 0; cube_idx++)
    {
        int pair_idx = has_pair(cubes[cube_idx], cubes, counts, cube_idx);
        if(pair_idx > 0){
            counts[pair_idx] += counts[cube_idx];
            counts[cube_idx] = 0;
            cubes[cube_idx] = 0;
        }
    }

}

uint64_t get_pair_count(uint64_t counts[], size_t size){

    uint64_t pairs = 0;
    uint64_t count = 0;
    for (size_t idx = 0; idx < size; idx++)
    {
        count = counts[idx];
        if(count > 0){
            pairs += count * (count - 1);
        }
    }
    
    return pairs;
}