#include <stdio.h>
#include <stdlib.h>

int main(){
    // malloc -> memory allocation, allow dynamic allocation of mem in c

    int number = 0;
    printf("Enter the number of grades :");
    scanf("%d", &number);


    // in malloc, we multiply the number against the bytes / size required by a data type
    char *grades = malloc(number * sizeof(char));

    // Every allocated malloc, when its no longer used, it needs to be freed
    free(grades);

    // But free is not the end of the story, we will need to free the pointer of the variables also
    // if we dont it will be a `dangling pointers`
    grades = NULL;

    return 0;
}
