#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main

#include <string.h>
#include <time.h>

#ifndef APPEND_COUNT
#define APPEND_COUNT 50000000u
#endif

int main(void){
    DynamicArr arr;
    initialize(&arr);

    clock_t start = clock();
    for(size_t i = 0; i < APPEND_COUNT; i++){
        if(append(&arr, (char)('a' + i % 26)) != 0){ fprintf(stderr, "append failed at i=%zu\n", i); return 1; }

        if(arr.size != i + 1 || arr.size > arr.capacity){
            fprintf(stderr, "invariant broken at i=%zu size=%zu cap=%zu\n", i, arr.size, arr.capacity);
            return 1;
        }
    }
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    for(size_t i = 0; i < APPEND_COUNT; i++){
        if(arr.entry[i] != (char)('a' + i % 26)){
            fprintf(stderr, "corrupt data at i=%zu\n", i);
            return 1;
        }
    }

    fprintf(stderr, "OK: %u appends, size=%zu cap=%zu, %.2fs\n", APPEND_COUNT, arr.size, arr.capacity, seconds);
    free(arr.entry);
    return 0;
}
