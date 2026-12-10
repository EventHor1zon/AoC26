
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.c>

#define RAINBOW_SZ 6
/** roygbv **/ 
uint8_t offset_table[RAINBOW_SZ][RAINBOW_SZ] = {
         /* r, o, y, g, b, v 
  /* r */  {6, 1, 2, 3, 4, 5}, 
  /* o */  {5, 6, 1, 2, 3, 4}, 
  /* y */  {4, 5, 6, 1, 2, 3},
  /* g */  {3, 4, 5, 6, 1, 2},
  /* b */  {2, 3, 4, 5, 6, 1},
  /* v */  {1, 2, 3, 4, 5, 6},
};

// speed it up with some memory!
// Align the memory!
static uint8_t ref[0x7A] __attribute__((Aligned(64))) = {0};
static uint8_t filebuffer[4096] __attribute__((Aligned(64)))= {0};

int main(int argc, char **argv) 
{
    const char *usage = "<prog> <input_file>";

    if(argc < 2) {
        printf("%s", usage);
        exit(0);
    }
    // use posix file io instead of c library
    int fd = open(argv[1], O_RDONLY);

    if(!fd) {
        printf("Error opening file! %s\n", argv[1]);
        exit(1);
    }
    
    uint32_t total_steps = 0;
    uint8_t curr_idx = 0;
    struct timespec start, end; 
    clock_gettime(CLOCK_MONOTONIC, &start);

    ref[0x72] = 0;
    ref[0x6f] = 1;
    ref[0x79] = 2;
    ref[0x67] = 3;
    ref[0x62] = 4;
    ref[0x76] = 5;

    uint32_t instructions_read = read(fd, filebuffer, sizeof(filebuffer));
    uint8_t * instr_ptr = &filebuffer[0];

    // given we know we have valid instructions 
    // until the newline, we can drop the initial validation 
    // check 
    while(instructions_read-- > 1)
    {
        total_steps += offset_table[curr_idx][ref[*instr_ptr]];
        curr_idx = ref[*instr_ptr++];
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken = (end.tv_sec - start.tv_sec) + ((end.tv_nsec - start.tv_nsec) / 1E9);
    
    printf("Total steps: %u\n", total_steps);
    printf("Time taken: %.8fs\n", time_taken);
    close(fd);
}
