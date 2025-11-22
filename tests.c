#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

#define THRESHOLD 25

uint64_t pack_single_cube(const uint8_t input[64])
{
    uint64_t cube = 0;

    for (int z = 0; z < 4; z++)
    for (int y = 0; y < 4; y++)
    for (int x = 0; x < 4; x++)
    {
        int idx = x + 4 * (y + 4 * z);
        uint8_t bit = (input[idx] > THRESHOLD) ? 1 : 0;

        if (!bit) continue;

        int bit_index = 63 - (z * 16 + y * 4 + x);
        cube |= (uint64_t)1 << bit_index;
    }

    return cube;
}

void test_all_zero()
{
    uint8_t data[64] = {0};
    uint64_t cube = pack_single_cube(data);
    assert(cube == 0);
    printf("test_all_zero passed\n");
}

void test_all_one()
{
    uint8_t data[64];
    for (int i = 0; i < 64; i++)
        data[i] = 255;

    uint64_t cube = pack_single_cube(data);
    assert(cube == 0xFFFFFFFFFFFFFFFFULL);
    printf("test_all_one passed\n");
}

void test_single_bit()
{
    uint8_t data[64] = {0};

    
    data[0] = 255;   

    uint64_t cube = pack_single_cube(data);

    uint64_t expected = 1ULL << 63;
    assert(cube == expected);

    printf("test_single_bit passed\n");
}

void test_last_bit()
{
    uint8_t data[64] = {0};


    data[63] = 255;

    uint64_t cube = pack_single_cube(data);

    uint64_t expected = 1ULL;
    assert(cube == expected);

    printf("test_last_bit passed\n");
}

void test_checkerboard()
{
    uint8_t data[64];

    for (int i = 0; i < 64; i++)
        data[i] = (i % 2 == 0) ? 37 : 0;

    uint64_t cube = pack_single_cube(data);

    uint64_t expected = 0;
    for (int i = 0; i < 64; i += 2)
    {
        int bit_index = 63 - i;
        expected |= (1ULL << bit_index);
    }

    assert(cube == expected);

    printf("test_checkerboard passed\n");
}

void test_8th_bit()
{
    uint8_t block[64] = {0};
    block[56] = 255;  

    uint64_t cube = pack_single_cube(block);
    uint64_t expected = 128;

    assert(cube == expected);

    printf("test_8th_bit passed\n\n");
}

void cube_packing_tests(){
    test_all_zero();
    test_all_one();
    test_single_bit();
    test_last_bit();
    test_checkerboard();
    test_8th_bit();
    printf("\nAll cube packing tests passed.\n");
}

int main()
{
    cube_packing_tests();
    return 0;
}
