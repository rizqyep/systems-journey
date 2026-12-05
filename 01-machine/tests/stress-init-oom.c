#include <stdlib.h>
static void *failing_malloc(size_t n){ (void)n; return NULL; }
#define malloc failing_malloc
#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main
#undef malloc
int main(void){
    DynamicArr arr;
    printf("initialize rc=%d\n", initialize(&arr));
    return 0;
}
