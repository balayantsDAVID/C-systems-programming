#include <stdio.h>
#define SIZE 7

void InputArray(int arr[], int size);
void MoveItems(int arr[], int size);
void PrintArray(int arr[], int size);

int main()
{
    int arr[SIZE];

    InputArray(arr, SIZE);

    MoveItems(arr, SIZE);

    PrintArray(arr, SIZE);
}

void InputArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Please input a number for %d: ", i + 1);
        scanf("%d", arr + i);
    }
}

void MoveItems(int arr[], int size)
{
    int tmp_item = 0;
    for (int i = 0; i < size / 2; i++)
    {
        tmp_item = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = tmp_item;
    }
}

void PrintArray(int arr[], int size)
{
    printf("The array's items are:\n");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
}