#include "foo.h"

int main(){
    int size = get_size();

    int* arr = (int*)malloc(sizeof(int) * size);
    if(arr == NULL){
        perror("Arr create error!\n");
        exit(1);
    }

    init_array(arr, size);

    printf("Old array: ");
    print_array(arr, size);
    printf("\n");
    
    int evens = even_count(arr, size);
    
    int* arr_new = (int*)malloc(sizeof(int) * evens);

    init_new_array(arr, arr_new, size, evens);

    printf("New array: ");
    print_array(arr_new, evens);
    printf("\n");

    free(arr);
    free(arr_new);
}