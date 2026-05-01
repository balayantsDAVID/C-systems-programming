#include <stdio.h>
#define SIZE 8

void init_array(float *array, int size);
int descending_array(float *array, int size);
int ascending_array(float *array, int size);

int main()
{
    float arr[SIZE] = {};
    init_array(arr, SIZE);

    int descending = descending_array(arr, SIZE);
    int ascending = ascending_array(arr, SIZE);

    if (descending == 0)
    {
        printf("The array is descending!\n");
    }
    else if (ascending == 0)
    {
        printf("The array is ascending!\n");
    }
    else
    {
        printf("Alo!\n");
        return 1;
    }

    return 0;
}

void init_array(float *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Please input a number for aray: \n");
        scanf("%f", array + i);
    }
}

int descending_array(float *array, int size)
{
    int flag_descenfing = 0;
    for (int i = 0; i < size - 1; i++)
    {
        if (array[i] < array[i + 1])
        {
            flag_descenfing = 1;
            break;
        }
    }

    return flag_descenfing;
}

int ascending_array(float *array, int size)
{
    int flag_ascending = 0;
    for (int i = 0; i < size - 1; i++)
    {
        if (array[i] > array[i + 1])
        {
            flag_ascending = 1;
            break;
        }
    }

    return flag_ascending;
}