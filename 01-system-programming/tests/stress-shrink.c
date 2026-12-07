#include <string.h>
static int reallocFailing = 0;
static void *flaky_realloc(void *p, size_t n){ return reallocFailing ? NULL : realloc(p, n); }
#define realloc flaky_realloc
#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main
#undef realloc

#define FAIL(...) do { fprintf(stderr, "FAIL: " __VA_ARGS__); fputc('\n', stderr); return 1; } while(0)

int main(void){
    DynamicArr arr;
    initialize(&arr);
    char out;

    for(int i = 0; i < 1024; i++) append(&arr, (char)i);
    size_t peak = arr.capacity;
    size_t minCap = peak;
    for(int i = 1023; i >= 0; i--){
        if(pop(&arr, &out) != 0) FAIL("pop failed at size %d", i);
        if(out != (char)i) FAIL("value wrong at %d", i);
        if(arr.size > arr.capacity) FAIL("size>cap at %d", i);
        if(arr.capacity < minCap) minCap = arr.capacity;
        for(size_t j = 0; j < arr.size; j++) if(arr.entry[j] != (char)j) FAIL("data corrupt after shrink, size=%zu", arr.size);
    }
    fprintf(stderr, "drain: peak cap=%zu, min cap=%zu, final cap=%zu\n", peak, minCap, arr.capacity);

    DynamicArr t; initialize(&t);
    for(int i = 0; i < 64; i++) append(&t, 'x');
    while(t.size > t.capacity / 4 + 1) pop(&t, &out);
    int changes = 0; size_t prev = t.capacity;
    for(int i = 0; i < 1000; i++){
        pop(&t, &out); if(t.capacity != prev){ changes++; prev = t.capacity; }
        append(&t, 'x'); if(t.capacity != prev){ changes++; prev = t.capacity; }
        append(&t, 'x'); if(t.capacity != prev){ changes++; prev = t.capacity; }
        pop(&t, &out); if(t.capacity != prev){ changes++; prev = t.capacity; }
    }
    fprintf(stderr, "thrash test: %d capacity changes in 4000 ops (size=%zu cap=%zu)\n", changes, t.size, t.capacity);

    DynamicArr f; initialize(&f);
    for(int i = 0; i < 64; i++) append(&f, 'y');
    reallocFailing = 1;
    int firstFail = -1;
    for(int i = 0; i < 64; i++){
        size_t before = f.size;
        int rc = pop(&f, &out);
        if(rc != 0){ firstFail = i; fprintf(stderr, "shrink-fail: pop returned %d, size %zu -> %zu, out='%c'\n", rc, before, f.size, out); break; }
    }
    if(firstFail < 0) fprintf(stderr, "shrink-fail: all pops returned 0\n");
    return 0;
}
