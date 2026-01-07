#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <math.h>
#include <errno.h>
#include <string.h>

#define ADDRESS_LENGTH 64  // 64-bit memory addressing

typedef struct cache_line{
    int valid;
    char tag[65];
    int LRU_counter;
} Cache_Line;

void print_summary(int hits, int misses, int evictions);

void print_usage(char* argv[]);

void run_cache_simulator(int s, int E, int b, char* trace_file, int verbose_flag, int* hits, int* misses, int* evictions);

Cache_Line** initialize_cache(int s, int E);

void free_cache(Cache_Line** cache, int s, int E);

void execute_cache_simulator(int s, int E, int b, FILE* trace_file, int verbose_flag, int* hits, int* misses, int* evictions);

void hex_to_binary(char* hex, char* binary);

void remove_newline(char* str);

void use_cache(Cache_Line** cache, int set_index, char* tag, int E, int LRU_counter, int verbose_flag, int* hits, int* misses, int* evictions);
