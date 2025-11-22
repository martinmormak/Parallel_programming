#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "mirror.h"
#include "nodes.h"
#include "tree.h"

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

    Node *root = NULL;

    for(int i = 0; i < 4; i++){
        uint64_t cube = cubes[i];
        uint64_t x = mirror_x(cube);
        uint64_t y = mirror_y(cube);
        uint64_t z = mirror_z(cube);
        uint64_t xy = mirror_xy(cube);
        uint64_t xz = mirror_xz(cube);
        uint64_t yz = mirror_yz(cube);
        uint64_t xyz = mirror_xyz(cube);
        printf("Original: %ld\n",cube);
        root = add_node(root,cube);
        printf("Mirror X: %ld\n",x);
        root = add_node(root,x);
        printf("Mirror Y: %ld\n",y);
        root = add_node(root,y);
        printf("Mirror Z: %ld\n",z);
        root = add_node(root,z);
        printf("Mirror XY: %ld\n",xy);
        root = add_node(root,xy);
        printf("Mirror XZ: %ld\n",xz);
        root = add_node(root,xz);
        printf("Mirror YZ: %ld\n",yz);
        root = add_node(root,yz);
        printf("Mirror XYZ: %ld\n",xyz);
        root = add_node(root,xyz);
    }

    print_tree(root,0);
    printf("\n");
    return 0;
}