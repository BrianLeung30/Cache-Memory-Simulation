// I used GitHub Copilot in this project.
// I only used the autocomplete feature. I did not prompt the chatbot for code.

#include "header.h"

/*
 * starting point
 */
int main(int argc, char* argv[])
{
    int s = -1;
    int E = -1;
    int b = -1;
    char* trace_file = NULL;
    int verbose_flag = 0;

    // parse command line args
    char c = '\0';
	while ((c = getopt(argc, argv, "s:E:b:t:vh")) != -1) {
        switch (c) {
            case 's':
            // Store set index bits
                s = atoi(optarg);
                break;
            case 'E':
            // Store lines per set
                E = atoi(optarg);
                break;
            case 'b':
            // Store block offset bits
                b = atoi(optarg);
                break;
            case 't':
            // Store trace file name
                trace_file = optarg;
                break;
            case 'v':
            // Set verbose flag
                verbose_flag = 1;
                break;
            case 'h':
            // print usage info and exit
                print_usage(argv);
                exit(0);
            default:
            // unrecognized flag - print usage info and exit with error
                print_usage(argv);
                exit(1);
        }
    }

    // missing one or more required command line args
    if (s == -1 || E == -1 || b == -1 || trace_file == NULL) {
        // print error message, usage info and exit with error
        printf("Error: Missing required command line argument\n");
        print_usage(argv);
        exit(1);
    }
    
    int hits = 0, misses = 0, evictions = 0;

    // run the cache simulator
    run_cache_simulator(s, E, b, trace_file, verbose_flag, &hits, &misses, &evictions);

    // print the summary
    print_summary(hits, misses, evictions);

    return 0;
}
