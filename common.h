#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define W 1024
#define H 1024
#define D 64
#define THRESHOLD 25

// block size
#define BX 4
#define BY 4
#define BZ 4

// grid sizes
#define NX (W / BX) // 256
#define NY (H / BY)
#define NZ (D / BZ)

size_t DATA_SIZE = (size_t)W * H * D;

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

    fclose(file);
    return buffer;
}

void pack_threshold_msb(const uint8_t *input_data, uint8_t *output_data)
{

    int out_index = 0;

    uint8_t byte = 0;
    uint8_t bit_position = 7;

    for (int data_index = 0; data_index < DATA_SIZE; data_index++)
    {
        uint8_t bit = (input_data[data_index] > THRESHOLD);

        byte |= (bit << bit_position);
        bit_position--;

        if (bit_position < 0)
        {
            output_data[out_index++] = byte;
            byte = 0;
            bit_position = 7;
        }
    }
}

void separate_to_cubes(const uint8_t *input_data, uint64_t *cubes)
{
    for (size_t x = 0; x < W / 4; x++)
    {
        for (size_t y = 0; y < H / 4; y++)
        {
            for (size_t z = 0; z < D / 4; z++)
            {
                make_cube(input_data, cubes, x, y, z);
            }
        }
    }
}

void make_cube(const uint8_t *input_data, uint64_t *cubes, int x, int y, int z){
    uint8_t MAX_BIT_INDEX = 63;
    
    int out_index = x + 256 * y + 65536 * z;
    uint8_t byte = 0;
    uint8_t bit_position = MAX_BIT_INDEX;

    for (int data_index = 0; bit_position >= 0; data_index++)
    {
        uint8_t bit = (input_data[data_index] > THRESHOLD);
        byte |= (bit << bit_position);
        bit_position--;
    }

    cubes[out_index] = byte;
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
