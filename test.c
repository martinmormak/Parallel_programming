#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "mirror.h"

uint64_t rand_u64() {
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) {
        r = (r << 16) | (uint64_t)(rand() & 0xFFFF);
    }
    return r;
}

void print_bits(uint64_t value) {
    for (int i = 63; i >= 0; i--) {
        uint64_t bit = (value >> i) & 1ULL;
        putchar(bit ? '1' : '0');

        // Optional grouping (e.g., 8-bit groups)
        if (i % 4 == 0 && i != 0)
            putchar(' ');
        if (i % 16 == 0 && i != 0)
            putchar('\n');
    }
    putchar('\n');
}

void print_bits_3d(uint64_t v) {
    for (int z = 0; z < 4; z++) {
        printf("z = %d\n", z);

        for (int y = 0; y < 4; y++) {

            for (int x = 0; x < 4; x++) {
                int bitIndex = z * 16 + y * 4 + x;
                uint64_t bit = (v >> bitIndex) & 1ULL;
                putchar(bit ? '1' : '0');
            }

            putchar('\n'); // next row (y)
        }

        putchar('\n');     // next layer (z)
    }
}

int main() {
    uint64_t x = rand_u64();
    printf("Original: %ld\n",x);
    printf("Original\n");
    print_bits_3d(x);
    printf("mirror_x\n");
    print_bits_3d(mirror_x(x));
    printf("mirror_y\n");
    print_bits_3d(mirror_y(x));
    printf("mirror_z\n");
    print_bits_3d(mirror_z(x));
    return 0;
}