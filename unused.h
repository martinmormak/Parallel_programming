#include "common.h"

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
