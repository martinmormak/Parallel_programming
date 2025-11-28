#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define W 1024
#define H 1024
#define D 64
#define THRESHOLD 25

// block size
#define BW 4
#define BH 4
#define BD 4


size_t DATA_SIZE = (size_t) W * H * D;

void exit_with_error(const char *msg)
{
    perror(msg);
    exit(1);
}

double timespec_to_sec(const struct timespec *t)
{
    return t->tv_sec + t->tv_nsec * 1e-9;
}

uint8_t *read_data(const char *filename)
{

    // OPEN FILE
    FILE *file = fopen(filename, "rb");
    if (!file)
        exit_with_error("fopen");

    // ALLOCATE MEMORY
    uint8_t *buffer = malloc(DATA_SIZE * sizeof(uint8_t));
    if (!buffer)
    {
        fclose(file);
        exit_with_error("Memory allocation failed (read data)");
    }

    // READ DATA
    size_t read = fread(buffer, 1, DATA_SIZE, file);
    if (read != DATA_SIZE)
        fprintf(stderr, "Warning: expected %zu bytes but read %zu\n", DATA_SIZE, read);

    printf("AMOUNT OF DATA READ: %ld\n", read);
    fclose(file);
    return buffer;
}

void pack_threshold_msb_cubes2(const uint8_t *input_data, uint64_t *cubes)
{
    int cubes_w = W / BW;
    int cubes_h = H / BH;
    int cubes_d = D / BD;

    // Clear cubes array
    memset(cubes, 0, cubes_w * cubes_h * cubes_d * sizeof(uint64_t));

    for (int z = 0; z < D; z++)
    {
        for (int y = 0; y < H; y++)
        {
            for (int x = 0; x < W; x++)
            {
                // Threshold the input
                uint8_t bit = (input_data[x + W * (y + H * z)] > THRESHOLD) ? 1 : 0;
                if(bit == 0) continue;

                // Determine which 4x4x4 cube this voxel belongs to
                int cube_x = x / 4;
                int cube_y = y / 4;
                int cube_z = z / 4;
                int cube_index = cube_x + cubes_w * (cube_y + cubes_h * cube_z); // flattened 1024x1024 cube array

                // Local coordinates inside the 4x4x4 cube
                int local_x = x % 4;
                int local_y = y % 4;
                int local_z = z % 4;

                // Bit index inside the cube (MSB-first)
                int bit_index = 63 - (local_z * 16 + local_y * 4 + local_x);

                // Set the bit if needed
                if (bit)
                    cubes[cube_index] |= ((uint64_t)1 << bit_index);
            }
        }
    }
}

void pack_threshold_msb_cubes(const uint8_t *input_data, uint64_t *cubes)
{
    // Clear cubes array
    memset(cubes, 0, W * H * sizeof(uint64_t));

    for (int z = 0; z < D; z++)
    {
        for (int y = 0; y < H; y++)
        {
            for (int x = 0; x < W; x++)
            {
                // Threshold the input
                uint8_t bit = (input_data[x + W * (y + H * z)] > THRESHOLD) ? 1 : 0;
                if(bit == 0) continue;

                // Determine which 4x4x4 cube this voxel belongs to
                int cube_x = x / 4;
                int cube_y = y / 4;
                int cube_index = cube_y * 1024 + cube_x; // flattened 1024x1024 cube array

                // Local coordinates inside the 4x4x4 cube
                int local_x = x % 4;
                int local_y = y % 4;
                int local_z = z % 4;

                // Bit index inside the cube (MSB-first)
                int bit_index = 63 - (local_z * 16 + local_y * 4 + local_x);

                // Set the bit if needed
                if (bit)
                    cubes[cube_index] |= ((uint64_t)1 << bit_index);
            }
        }
    }
}