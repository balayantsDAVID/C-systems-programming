#include <stdio.h>

int main()
{
    int num = 0;
    printf("Include the quantity of numbers (range of numbers from 1 to N)!\n");
    scanf("%d", &num);

    if (num <= 0)
    {
        printf("The number must be greater than 0");
        return 1;
    }

    int arr[num - 1];
    int arr_sum = 0;
    printf("Please enter numbers from 1 to N (one number must be missing)\n");

    for (int i = 0; i < num - 1; i++)
    {
        scanf("%d", &arr[i]);
        arr_sum += arr[i];
    }

    int sum = num * (num + 1) / 2;
    int missing = sum - arr_sum;

    printf("The missing number is %d\n", missing);

    return 0;
}