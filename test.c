#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "mirror.h"
#include "nodes.h"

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
    uint64_t *cubes = malloc(100 * sizeof(uint8_t));
    cubes[0] = 1;
    cubes[1] = 2;
    cubes[2] = 3;
    cubes[3] = 4;

    for(int i = 0; i < 4; i++){
        uint64_t cube = cubes[i];
        uint64_t x = mirror_x(cube);
        uint64_t y = mirror_y(cube);
        uint64_t z = mirror_z(cube);
        uint64_t xy = mirror_xy(cube);
        uint64_t xz = mirror_xz(cube);
        uint64_t yz = mirror_yz(cube);
        uint64_t xyz = mirror_xyz(cube);
        printf("Original: %lld\n",cube);
        add_node_non_recursive(cube);
        printf("Mirror X: %lld\n",x);
        add_node_non_recursive(x);
        printf("Mirror Y: %lld\n",y);
        add_node_non_recursive(y);
        printf("Mirror Z: %lld\n",z);
        add_node_non_recursive(z);
        printf("Mirror XY: %lld\n",xy);
        add_node_non_recursive(xy);
        printf("Mirror XZ: %lld\n",xz);
        add_node_non_recursive(xz);
        printf("Mirror YZ: %lld\n",yz);
        add_node_non_recursive(yz);
        printf("Mirror XYZ: %lld\n",xyz);
        add_node_non_recursive(xyz);
    }

    print_tree_from_root();
    printf("\n");
    return 0;
}