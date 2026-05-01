#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void init_array(int *arr, int size);

int main()
{
    int rows = 0;
    printf("Please input rows\n");
    scanf("%d", &rows);

    int columns = 0;
    printf("Please input columns\n");
    scanf("%d", &columns);

    int **arr = (int **)calloc(rows, sizeof(int *));
    for (int i = 0; i < rows; i++)
    {
        arr[i] = (int *)calloc(columns, sizeof(int));
        printf("Array %d elements are: ", i + 1);
        init_array(arr[i], columns);
        free(arr[i]);
    }

    free(arr);
}

void init_array(int *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = arc4random() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");
}