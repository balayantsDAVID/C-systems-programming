#include "foo.h"

int get_size(){
    int size = 0;
    while(size <= 1){
        printf("Please input a number greater than 1!\n");
        scanf("%d", &size);
    }
    return size;
}

void init_array(int* arr, int size){
    for (int i = 0; i < size; i++)
    {
        arr[i] = arc4random() % 100;
    }    
}

int even_count (int* arr, int size){
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if(arr[i] % 2 == 0){
            count++;
        }
    }
    return count;
}

void init_new_array(int* arr, int* arr_new, int size, int size_new){
    int j = 0;
    for (int i = 0; i < size; i++)
    {
        if(arr[i] % 2 == 0){
            arr_new[j] = arr[i];
            j++;
        }
    }    
}

void print_array(int* arr, int size){
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    
}