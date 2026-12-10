#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char **argv) 
{
    const char *usage = "<prog> <input_file>";
    uint8_t filebuffer[4096] = {0};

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

    uint32_t instr = read(fd, filebuffer, sizeof(filebuffer));
    // performance = (1 / memory)?
    uint8_t order[] = {0x72, 0x76, 0x62, 0x67, 0x79, 0x6f};
    uint32_t arr[256] = {0};

    uint8_t *ptr = filebuffer; 
    while(*ptr != NULL) {
        ++arr[*ptr++];
    }

    printf("Total values - R: %u O: %u Y: %u G: %u B: %u V: %u\n", arr[order[0]], arr[order[1]], arr[order[2]], arr[order[3]], arr[order[4]], arr[order[5]]);

    int64_t total_steps = 0;
  
    for(uint8_t i=0; i < sizeof(order); i++) {
        if(arr[order[i]] > 0) {
            // aside from the first loop (starting on red) 
            // a transition between colours is 5 steps not 6 
            // if next colour is available, else -1 until next colour
            if(i > 0) {
                total_steps -= 1;
            }
            total_steps += (6 * arr[order[i]]);
        }
        else {
          total_steps -= 1;
        }
    }
    printf("Total steps according to my totally not gimpy counting... %ld\n", total_steps);
}
