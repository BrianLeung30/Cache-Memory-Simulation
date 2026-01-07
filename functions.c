#include "header.h"

/* 
 * this function provides a standard way for your cache
 * simulator to display its final statistics (i.e., hit and miss)
 */ 
void print_summary(int hits, int misses, int evictions)
{
    printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
}

/*
 * print usage info
 */
void print_usage(char* argv[])
{
    printf("Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n", argv[0]);
    printf("Options:\n");
    printf("  -h         Print this help message.\n");
    printf("  -v         Optional verbose flag.\n");
    printf("  -s <num>   Number of set index bits.\n");
    printf("  -E <num>   Number of lines per set.\n");
    printf("  -b <num>   Number of block offset bits.\n");
    printf("  -t <file>  Trace file.\n");
    printf("\nExamples:\n");
    printf("  linux>  %s -s 4 -E 1 -b 4 -t traces/trace01.dat\n", argv[0]);
    printf("  linux>  %s -v -s 8 -E 2 -b 4 -t traces/trace01.dat\n", argv[0]);
    exit(0);
}

// run the cache simulator
void run_cache_simulator(int s, int E, int b, char* trace_file, int verbose_flag, int* hits, int* misses, int* evictions) {
    // open the trace file
    FILE* file = fopen(trace_file, "r");

    // check if file opened successfully
    if (file == NULL) {
        printf("Error: Could not open file %s\n", trace_file);
        exit(1);
    }
    // execute the cache simulator
    execute_cache_simulator(s, E, b, file, verbose_flag, hits, misses, evictions);

    // close the trace file
    fclose(file);
}

// initialize the cache array
Cache_Line** initialize_cache(int s, int E) {
    // allocate memory for the cache - a 2D array represented as a 1D array
    Cache_Line** cache = malloc(pow(2, s) * E * sizeof(Cache_Line*));

    // initialize each cache line
    for (int i = 0; i < pow(2, s) * E; i++) {
        // allocate memory for each cache line
        Cache_Line* new_line = malloc(sizeof(Cache_Line));

        // check if malloc was successful
        if (new_line == NULL) {
            printf("Error: malloc failed\n");
            exit(1);
        }

        // initialize the cache line
        cache[i] = new_line;
        cache[i]->valid = 0;
        cache[i]->LRU_counter = 0;
    }

    return cache;
}

// free the cache memory
void free_cache(Cache_Line** cache, int s, int E) {
    for (int i = 0; i < pow(2, s) * E; i++) {
        free(cache[i]);
    }
    free(cache);
}

// execute the cache simulator
void execute_cache_simulator(int s, int E, int b, FILE* trace_file, int verbose_flag, int* hits, int* misses, int* evictions)
{
    // initialize the cache
    Cache_Line** cache = initialize_cache(s, E);

    char buffer[100];
    char* operation, *address, binary_address[ADDRESS_LENGTH + 1];
    char tag[65] = "0";
    int set_index = -1;
    int LRU_counter = 0;

    while (fgets(buffer, 100, trace_file)) {
        remove_newline(buffer);
        
        if (buffer[0] != 'I')
        {
            if (verbose_flag)
            {
                printf("%s", buffer + 1);
            }
            // parse the line - trying to obtain operation, set_index, and tag
            operation = strtok(buffer + 1, " "); // skip the leading space
            address = strtok(NULL, ",");
            hex_to_binary(address, binary_address); // convert hex address to binary
            binary_address[strlen(binary_address) - b] = '\0'; // remove block offset bits
            set_index = (int)strtol(binary_address + strlen(binary_address) - s, NULL, 2); // extract set index bits
            strncpy(tag, binary_address, strlen(binary_address)); // extract tag bits
            tag[strlen(binary_address) - s] = '\0';

            if (strcmp(operation, "M") == 0) { // modify is a load followed by a store
                // Perform two use_cache to simulate the load and store
                use_cache(cache, set_index, tag, E, LRU_counter, verbose_flag, hits, misses, evictions);
                use_cache(cache, set_index, tag, E, LRU_counter, verbose_flag, hits, misses, evictions);
                if (verbose_flag) {
                    printf("\n");
                }

            }
            else if (strcmp(operation, "L") ==0 || strcmp(operation, "S") == 0) { // load or store
                // Perform one use_cache to simulate the load or store
                use_cache(cache, set_index, tag, E, LRU_counter, verbose_flag, hits, misses, evictions);
                if (verbose_flag) {
                    printf("\n");
                }
            }
            else { // invalid operation
                printf("Error: Invalid operation %s\n", operation);
                exit(1);
            }
        }
        LRU_counter++; // increment LRU counter
    }

    // free the cache memory
    free_cache(cache, s, E);
}

void hex_to_binary(char* hex, char* binary) {
    // initialize binary string
    binary[0] = '\0';

    // convert each hex digit to binary
    for (int i = 0; i < strlen(hex); i++) {
        switch (hex[i]) {
            case '0':
                strcat(binary, "0000");
                break;
            case '1':
                strcat(binary, "0001");
                break;
            case '2':
                strcat(binary, "0010");
                break;
            case '3':
                strcat(binary, "0011");
                break;
            case '4':
                strcat(binary, "0100");
                break;
            case '5':
                strcat(binary, "0101");
                break;
            case '6':
                strcat(binary, "0110");
                break;
            case '7':
                strcat(binary, "0111");
                break;
            case '8':
                strcat(binary, "1000");
                break;
            case '9':
                strcat(binary, "1001");
                break;
            case 'a':
            case 'A':
                strcat(binary, "1010");
                break;
            case 'b':
            case 'B':
                strcat(binary, "1011");
                break;
            case 'c':
            case 'C':
                strcat(binary, "1100");
                break;
            case 'd':
            case 'D':
                strcat(binary, "1101");
                break;
            case 'e':
            case 'E':
                strcat(binary, "1110");
                break;
            case 'f':
            case 'F':
                strcat(binary, "1111");
                break;
            default:
                printf("Error: Invalid hex digit %c\n", hex[i]);
                exit(1);
        }
    }
}

void remove_newline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void use_cache(Cache_Line** cache, int set_index, char* tag, int E, int LRU_counter, int verbose_flag, int* hits, int* misses, int* evictions)
{
    // check for cache hit, miss, or eviction
    for (int i = 0; i < E; i++){ // iterate through lines in the set
        if (cache[(set_index * E) + i]->valid && strcmp(cache[(set_index * E) + i]->tag, tag) == 0){
            // cache HIT
            (*hits)++;
            cache[(set_index * E) + i]->LRU_counter = LRU_counter;
            if (verbose_flag) {
                printf(" hit");
            }
            break;
        }
        else if (i == E - 1) { // cache MISS
            (*misses)++;
            if (verbose_flag) {
                printf(" miss");
            }

            for (int j = 0; j < E; j++) { // check for empty line or eviction
                if (!cache[(set_index * E) + j]->valid) {
                    // empty line found, no eviction
                    cache[(set_index * E) + j]->valid = 1;
                    strcpy(cache[(set_index * E) + j]->tag, tag);
                    cache[(set_index * E) + j]->LRU_counter = LRU_counter;
                    break;
                }
                else if (j == E - 1) {
                    // eviction needed
                    (*evictions)++;
                    if (verbose_flag) {
                        printf(" eviction");
                    }
                    // find the least recently used line
                    int lru_index = 0;
                    for (int k = 1; k < E; k++) {
                        if (cache[(set_index * E) + k]->LRU_counter < cache[(set_index * E) + lru_index]->LRU_counter) {
                            lru_index = k;
                        }
                    }
                    // evict the LRU line and replace it with the new line
                    strcpy(cache[(set_index * E) + lru_index]->tag, tag);
                    cache[(set_index * E) + lru_index]->LRU_counter = LRU_counter;
                }
            }
        }
    }
}