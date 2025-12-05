#include <stdint.h>
#include <stdio.h>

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

void count_unique(uint64_t array[], size_t n, size_t counts[]){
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

void add_dupes(){

}

