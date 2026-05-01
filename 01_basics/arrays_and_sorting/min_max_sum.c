#include <stdio.h>

int main()
{
    int num = 0;
    printf("Please input the quantity of numbers!\n");
    scanf("%d", &num);

    int arr[num];
    int biggest = 0;
    int smallest = 1;
    int sum = 0;

    for (int i = 0; i < num; i++)
    {
        printf("Please input an integer for number %d:\n", i + 1);
        scanf("%d", &arr[i]);

        if (arr[i] >= biggest)
        {
            biggest = arr[i];
        }
        if (arr[i] <= smallest)
        {
            smallest = arr[i];
        }
    }

    sum = smallest + biggest;
    printf("The summ of the biggest and the smallest is: %d\n", sum);

    return 0;
}