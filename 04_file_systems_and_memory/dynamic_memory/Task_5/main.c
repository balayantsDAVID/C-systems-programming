#include "foo.h"

int main(){
    int size = 0;
    while (size <= 1)
    {
        printf("please input number greater than 1\n");
        scanf("%d", &size);
    }
    
    int* arr = create_array(size);

    init_arr(arr, size);

    int max = find_max(arr, size);
    int min = find_min(arr, size);

    printf("The array is: ");
    print_arr(arr, size);
    printf("MAX of array -> %d\n", max);
    printf("MIN of array -> %d\n", min);

    return 0;
}