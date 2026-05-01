#include "foo.h"


int* create_array(int n){
    int* arr = (int*)malloc(sizeof(int) * n);
    if (arr == NULL)
    {
        perror("Create error!\n");
        exit(1);
        return NULL;
    }
    return arr;
}

int find_max(int *arr, int n){
    int max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if(max < arr[i]){
            max = arr[i];
        }
    }
    return max;
}

int find_min(int *arr, int n){
    int min = arr[0];
    for (int i = 1; i < n; i++)
    {
        if(min > arr[i]){
            min = arr[i];
        }
    }
    return min;
}

void init_arr(int *arr, int n){
    for (int i = 0; i < n; i++)
    {
        arr[i] = arc4random() % 100;
    }
    
}

void print_arr(int* arr, int n){
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}