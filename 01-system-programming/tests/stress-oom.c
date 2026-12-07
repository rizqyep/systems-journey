#include <stdlib.h>
static void *failing_realloc(void *p, size_t n){ (void)p; (void)n; return NULL; }
#define realloc failing_realloc
#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main
#undef realloc

int main(void){
    DynamicArr arr;
    initialize(&arr);
    for(int i = 0; i < 6; i++){
        int rc = append(&arr, 'x');
        printf("append %d: rc=%d size=%zu cap=%zu%s\n", i + 1, rc, arr.size, arr.capacity,
               arr.size > arr.capacity ? "  <-- OVERFLOW" : "");
    }
    return 0;
}
