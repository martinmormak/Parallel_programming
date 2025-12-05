#include "uthash.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    uint64_t value;     // key
    size_t count;       // occurrence count
    UT_hash_handle hh;  // uthash handle
} Entry;

void count_occurrences(const uint64_t *array, size_t n)
{
    Entry *table = NULL;  // hash map
    Entry *e;

    for (size_t i = 0; i < n; i++) {
        uint64_t v = array[i];

        // Look for existing entry
        HASH_FIND(hh, table, &v, sizeof(uint64_t), e);

        if (e) {
            e->count++;  // increment count
        } else {
            // Create new entry
            e = malloc(sizeof(*e));
            e->value = v;
            e->count = 1;
            HASH_ADD(hh, table, value, sizeof(uint64_t), e);
        }
    }

    // Print results
    Entry *cur, *tmp;
    HASH_ITER(hh, table, cur, tmp) {
        if(cur->count < 0) printf("%llu occurs %zu times\n",
               (unsigned long long)cur->value,
               cur->count);
    }

    // Free all entries
    HASH_ITER(hh, table, cur, tmp) {
        HASH_DEL(table, cur);
        free(cur);
    }
}
