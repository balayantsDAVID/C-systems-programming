#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please input the quantity of numbers!\n");
    scanf("%d", &number);

    int arr[number];

    for (int i = 0; i < number; i++)
    {
        printf("Input number %d for array!\n", i + 1);
        scanf("%d", &arr[i]);
    }

    for (int i = 0; i < number - 1; i++)
    {
        if (arr[i] < arr[i + 1])
        {
            printf("NO Descending!\n");
            return 1;
        }
    }

    printf("YES Descending!\n");
    return 0;
}
