#include <string.h>
#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main

#define FAIL(...) do { fprintf(stderr, "FAIL: " __VA_ARGS__); fputc('\n', stderr); return 1; } while(0)
#ifndef OPS
#define OPS 20000000u
#endif

int main(void){
    DynamicArr arr;
    if(initialize(&arr) != 0) return 1;
    char out = 'Z';

    if(pop(&arr, &out) != -1 || out != 'Z') FAIL("pop on empty must return -1 and leave out untouched");

    for(int i = 0; i < 1000; i++) append(&arr, (char)(i % 251));
    for(int i = 999; i >= 0; i--){
        if(pop(&arr, &out) != 0 || out != (char)(i % 251)) FAIL("LIFO order broken at i=%d", i);
    }
    if(arr.size != 0) FAIL("size=%zu after popping all", arr.size);
    if(pop(&arr, &out) != -1) FAIL("pop after drain must fail");
    if(arr.size != 0) FAIL("size changed by failed pop");

    char *model = malloc(OPS);
    size_t modelSize = 0;
    srand(12345);
    for(size_t op = 0; op < OPS; op++){
        int doPush = (rand() % 100) < 55;
        if(doPush){
            char c = (char)(rand() & 0xFF);
            if(append(&arr, c) != 0) FAIL("append failed at op %zu", op);
            model[modelSize++] = c;
        } else {
            int rc = pop(&arr, &out);
            if(modelSize == 0){
                if(rc != -1) FAIL("pop on empty returned %d at op %zu", rc, op);
            } else {
                if(rc != 0 || out != model[modelSize - 1]) FAIL("pop mismatch at op %zu", op);
                modelSize--;
            }
        }
        if(arr.size != modelSize || arr.size > arr.capacity) FAIL("size=%zu model=%zu cap=%zu at op %zu", arr.size, modelSize, arr.capacity, op);
    }
    if(memcmp(arr.entry, model, modelSize) != 0) FAIL("final contents differ");

    fprintf(stderr, "OK: %u random push/pop ops, final size=%zu cap=%zu\n", OPS, arr.size, arr.capacity);
    free(model);
    free(arr.entry);
    return 0;
}
