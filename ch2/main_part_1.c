
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>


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


int main(int argc, char **argv) 
{
    const char *usage = "<prog> <input_file>";

    if(argc < 2) {
        printf("%s", usage);
        exit(0);
    }

    FILE *ptr = NULL;

    ptr = fopen(argv[1], "r");

    if(ptr == NULL) {
        printf("Error opening file! %s\n", argv[1]);
        exit(1);
    }
    
    uint8_t cbuff;
    uint32_t total_steps = 0;
    uint8_t curr_idx = 0;
    uint8_t new_idx = 0;
    bool done = false;
    struct timespec start, end; 
    clock_gettime(CLOCK_MONOTONIC, &start);

    while(fread(&cbuff, sizeof(uint8_t), 1, ptr)) 
    {
        // character in range 0x61 -> 0x7a (lowercase)
        switch(cbuff) {
            case 0x72: // 'r' 
                new_idx = 0;
                break;
            case 0x6f: // 'o' 
                new_idx = 1;
                break;
            case 0x79: // 'y'
                new_idx = 2;
                break;
            case 0x67: // 'g'
                new_idx = 3;
                break;
            case 0x62: // 'b' 
                new_idx = 4;
                break;
            case 0x76: // 'v'
                new_idx = 5;
                break;
            case 0x0A:
            case 0x0D:
                done = true;
                break;
            default:
              printf("Unexpected input! %c\n", (char)cbuff);
              break;
        }
        if(!done) {
            total_steps += offset_table[curr_idx][new_idx];
            curr_idx = new_idx;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken = (end.tv_sec - start.tv_sec) + ((end.tv_nsec - start.tv_nsec) / 1E9);
    
    printf("Total steps: %u\n", total_steps);
    printf("Time taken: %.8fs\n", time_taken);
    fclose(ptr);
}
