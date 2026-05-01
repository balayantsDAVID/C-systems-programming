#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please insert the quantity of numbers: \n");
    scanf("%d", &number);

    int left_index = 0;
    int right_index = number - 1;
    int temp;

    int arr[number];

    printf("Please input the numbers for array:\n");
    for (int i = 0; i < number; i++)
    {
        scanf("%d", &arr[i]);
    }

    while (left_index < right_index)
    {
        if (arr[left_index] % 2 == 0)
        {
            left_index++;
        }
        else if (arr[right_index] % 2 != 0)
        {
            right_index--;
        }
        else
        {
            arr[left_index] = arr[right_index] + arr[left_index];
            arr[right_index] = arr[left_index] - arr[right_index];
            arr[left_index] = arr[left_index] - arr[right_index];
            left_index++;
            right_index--;
        }
    }

    printf("The clear array is: \n");
    for (int i = 0; i < number; i++)
    {
        printf("%d ", arr[i]);
    }
}
