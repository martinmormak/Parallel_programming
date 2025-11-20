#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define W 1024
#define H 1024
#define D 64
#define THRESH 25

// block size
#define BX 4
#define BY 4
#define BZ 4

// grid sizes
#define NX (W/BX) // 256
#define NY (H/BY)
#define NZ (D/BZ)

void exit_with_error(const char *msg){
    perror(msg);
    exit(1);
}

double timespec_to_sec(const struct timespec *t){
    return t->tv_sec + t->tv_nsec * 1e-9;
}

uint8_t *read_data(const char *filename){
    FILE *f = fopen(filename, "rb");
    if(!f) {
        exit_with_error("fopen");
    }

    size_t voxels_to_read = (size_t)W * H * D;
    uint8_t *buf = malloc(voxels_to_read);
    if(!buf) {
        exit_with_error("malloc volume");
    }

    size_t read = fread(buf, 1, voxels_to_read, f);
    if(read != voxels_to_read){
        fprintf(stderr, "Warning: expected %zu bytes but read %zu\n", voxels_to_read, read);
    }
    fclose(f);
    return buf;
}

void threshold_volume(uint8_t *vol, uint8_t *bits){
    size_t n = (size_t)W*H*D;
    for(size_t i=0;i<n;i++){
        bits[i] = (vol[i] > THRESH) ? 1 : 0;
    }
}

int main () {
    printf("SEQ: reading volume c8.raw (1024x1024x64)\n");
    uint8_t *vol = read_data("c8.raw");

    printf("SEQ: thresholding (>%d)\n", THRESH);
    uint8_t *bits = malloc((size_t)W*H*D);
    if(!bits) exit_with_error("malloc bits");
    threshold_volume(vol, bits);
    free(vol);

    size_t nblocks = (size_t)NX * NY * NZ;
    printf("SEQ: total blocks: %zu (grid %d x %d x %d)\n", nblocks, NX, NY, NZ);

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = timespec_to_sec(&t1) - timespec_to_sec(&t0);

    printf("SEQ: compute time = %.6f s\n", elapsed);

    free(bits);
    return 0;
}