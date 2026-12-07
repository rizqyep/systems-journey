#define main dynamic_arr_demo_main
#include "../01-dynamic-arr.c"
#undef main
int main(void){
    DynamicArr a; initialize(&a); char out;
    append(&a,'a');
    pop(&a,&out);
    printf("after push+pop: size=%zu cap=%zu\n", a.size, a.capacity);
    int rc = append(&a,'b');
    printf("append rc=%d size=%zu cap=%zu\n", rc, a.size, a.capacity);
    return 0;
}
