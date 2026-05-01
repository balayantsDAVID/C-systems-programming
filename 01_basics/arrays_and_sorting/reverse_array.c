#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please input the quantity of numbers!\n");
    scanf("%d", &number);

    float arr[number];
    float reversed[number];

    for (int i = 0; i < number; i++)
    {
        printf("Please input float number for %d:\n", i + 1);
        scanf("%f", &arr[i]);

        // reversed[number-1-i] = arr[i];
    }

    // VARITNT 1
    // for (int i = 0; i < number; i++)
    // {
    //     printf("Reversed numbers are: %f\n", arr[number - 1 - i]);
    // }

    // VARTIANT 2
    for (int i = number - 1; i >= 0; i--)
    {
        printf("Reversed numbers are: %f\n", arr[i]);
    }

    return 0;
}