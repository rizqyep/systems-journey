#include "hashtable,h"
#include <stdio.h>

int main(int argc, char **argv){
    if(argc != 3){
        printf("usage : %s <wordlist filename> <num guesses>\n");
        return EXIT_FAILURE;
    }

    char *filename = argv[1];
    uint32_t num_guesses = atol(argv[2]);


    const int tablesize = (1<<20);

}
