#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define HASH_TABLE_WIDTH 256
#define HASH_TABLE_DEPTH 16

typedef struct hash_entry {
    uint32_t value;
    uint32_t count;
} hash_table_entry_t;

static hash_table_entry_t hash_table[HASH_TABLE_WIDTH][HASH_TABLE_DEPTH] = {0};

static hash_table_entry_t * highest_counters[3];

uint8_t get_hash_value(uint32_t value)
{
    return value % UINT8_MAX;
}

hash_table_entry_t *search_hash_table(uint32_t value) 
{
    uint8_t hash = get_hash_value(value);

    for(uint32_t i=0; i < HASH_TABLE_DEPTH; i++)
    {
        if(hash_table[hash][i].value == value)
        {
            return &hash_table[hash][i];
        }
    }

    return NULL;
}

bool add_hash_table_entry(uint32_t value)
{
    uint8_t hash = get_hash_value(value);
    for(uint32_t i=0; i < HASH_TABLE_DEPTH; i++) 
    {
        if (hash_table[hash][i].count == 0) {
            hash_table[hash][i].value = value;
            hash_table[hash][i].count = 1;
            return true;
        }
    }
    return false;
}

uint8_t hash_table_depth_at_index(uint8_t index)
{
    uint8_t depth = 0;
    hash_table_entry_t *entry = &hash_table[index][depth];
    while(hash_table[index][depth].count != 0 &&
          depth < HASH_TABLE_DEPTH)
    {
        depth++;
    }
  
    return depth; 
}

void rank_lowest_count_values(hash_table_entry_t * candidate)
{
    // rank 0 as highest, 2 as lowest? 
    // it aint pretty but it works 
    if(candidate->count > highest_counters[2]->count)
    {
        // return early for obvious losers
        return;
    }
    // if somehow we have a zero here 
    if(candidate->count == 0)
    {
        return;
    }

    // do the truffle shuffle
    if(candidate->count < highest_counters[0]->count)
    {
        highest_counters[2] = highest_counters[1];
        highest_counters[1] = highest_counters[0];
        highest_counters[0] = candidate;
    }
    else if(candidate->count < highest_counters[1]->count)
    {
        highest_counters[2] = highest_counters[1];
        highest_counters[1] = candidate;
    }
    else if(candidate->count < highest_counters[2]->count)
    {
        highest_counters[2] = candidate;
    }

    return;
}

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

    uint32_t input = 0; 
    char linebuff[16] = {0};
    char *endptr;

    while(fgets(linebuff, 16, ptr) != NULL) {

        // get the number from the file line
        input = strtoul(linebuff, &endptr, 10);
        
        if(endptr == linebuff && input == 0)
        {
          printf("unable to parse line %s", linebuff);
          continue;
        }

        printf("Got %u!\n", input);

        // increment the hash table entry or create it 
        hash_table_entry_t *entry = search_hash_table(input);
        if(entry == NULL) {
            bool success = add_hash_table_entry(input);
            if(!success) {
                printf("Failure adding %u to the hash table! :(", input);
                break;
            }
        }
        else 
        {
            entry->count++;
        }
    }

    // find the highest three counters in the table 
    highest_counters[0] = &hash_table[0][0];
    highest_counters[1] = &hash_table[0][0];
    highest_counters[2] = &hash_table[0][0];

    for(uint32_t i=0; i < HASH_TABLE_WIDTH; i++) 
    {    
        if(hash_table[i][0].count == 0)
        {
            // we have no entries here
            continue;
        }

        for(uint8_t j=0; j < hash_table_depth_at_index(i); j++)
        {
            // traverse the hash list looking for highest count 
            rank_lowest_count_values(&hash_table[i][j]);
        }
    }
    
    printf("The highest ranking candidates!!\n");
    printf("\tFirst Place: %u ! With a count of %u\n", highest_counters[0]->value, highest_counters[0]->count);
    printf("\tSecond Place: %u ! With a count of %u\n", highest_counters[1]->value, highest_counters[1]->count);
    printf("\tThird Place: %u ! With a count of %u\n", highest_counters[2]->value, highest_counters[2]->count);
    printf("And Finally, the multiple of the answers is ...... %u !\n", (highest_counters[0]->value * highest_counters[1]->value * highest_counters[2]->value));
}

