#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void init_array(int *arr, int size);
int array_sum(int *arr, int size);

int main()
{
    int size = 0;
    printf("Please input length for array!\n");
    scanf("%d", &size);

    int *memory = (int *)calloc(size, sizeof(int));
    init_array(memory, size);

    int sum = array_sum(memory, size);
    printf("The sum of the array's elements is %d\n", sum);

    free(memory);
}

void init_array(int *arr, int size)
{
    printf("Array elements are: ");
    for (int i = 0; i < size; i++)
    {
        arr[i] = arc4random() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int array_sum(int *arr, int size)
{
    int sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += arr[i];
    }

    return sum;
}