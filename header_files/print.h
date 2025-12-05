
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