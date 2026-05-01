#include <stdio.h>

int main()
{
    int arr[3] = {};

    for (int i = 0; i < 3; i++)
    {
        printf("Please input side number\n");
        scanf("%d", &arr[i]);
    }

    if (arr[0] > 0 && arr[1] > 0 && arr[2] > 0 &&
        arr[0] + arr[1] > arr[2] &&
        arr[0] + arr[2] > arr[1] &&
        arr[1] + arr[2] > arr[0])
    {
        printf("The triangle is valid\n");
    }
    else
    {
        printf("The triangle is wrong!\n");
    }

    return 0;
}