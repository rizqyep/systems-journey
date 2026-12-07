#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char *entry;
    size_t size;
    size_t capacity;
}DynamicArr;

size_t MIN_CAPACITY = 4;

int append(DynamicArr *arr, char entry){
    if(arr->capacity == arr->size){
        printf("At Capacity, Reallocating!\n");
        size_t newCapacity = arr->capacity *2;
        char *tempEntry = realloc(arr->entry, newCapacity * sizeof(char));

        // handling case of OOM
        if(tempEntry == NULL){
            return -1;
        }

        arr->entry = tempEntry;
        arr->capacity = newCapacity;
    }

    // Handle if arr is close to out of bound
    arr->entry[arr->size] = entry;
    arr->size++;


    return 0;
}

int pop(DynamicArr *arr, char *out){

    if (arr->size == 0) {
        return -1;
    }

    *out = arr->entry[arr->size -1];
    arr->size--;

    size_t threshold = arr->capacity / 4 ;
    bool isBelowThreshold = arr->size <= arr->capacity /4;
    if(isBelowThreshold && threshold >= MIN_CAPACITY){
        char *temp = realloc(arr->entry, threshold * sizeof(char));
        if(temp != NULL){
            arr->entry = temp;
            arr->capacity = threshold;
        }
    }

    return 0;
}

int initialize(DynamicArr *arr){

    arr->entry = malloc(MIN_CAPACITY * sizeof(char));
    if(arr->entry == NULL){
        printf("Failed to allocate memory, OOM!!\n");
        return -1;
    }
    arr->size = 0;
    arr -> capacity = MIN_CAPACITY;

    return 0;
}

void diag(DynamicArr *arr){
    printf("Capacity Now : %zu\n", arr->capacity);
}

void showEntry(DynamicArr *arr){
    for(int i=0; i < arr->size ; i++){
        printf("%c ", arr->entry[i]);
    }
    printf("\n===========\n\n");
}

int main(){
    printf("Dynamicity\n");

    DynamicArr dynArr;
    initialize(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);


    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'a');
    diag(&dynArr);
    showEntry(&dynArr);

    append(&dynArr, 'b');
    diag(&dynArr);
    showEntry(&dynArr);



    free(dynArr.entry);
    dynArr.entry = NULL;
    return 0;
}
