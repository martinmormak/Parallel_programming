
#include <stdint.h>
void print_cube_side_by_side(uint64_t cube, size_t cube_idx) {
    printf("Cube %lld:\n", cube_idx);
    for (int y = 0; y < 4; y++) {              
        for (int z = 0; z < 4; z++) {         
            for (int x = 0; x < 4; x++) {     
                int bit_index = z*16 + y*4 + x;
                uint64_t mask = 1ULL << bit_index;
                printf("%c", (cube & mask) ? '#' : '.');
            }
            printf(" "); 
        }
        printf("\n");
    }
    printf("\n");
}